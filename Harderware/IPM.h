#ifndef __IPM_H
#define __IPM_H

#include "zf_common_typedef.h"

/*******************************************************************************
 * 逆透视（IPM）
 *
 * 一句话：把斜视相机拍到的那张"近大远小"的图，按"地面"重新铺成一张俯视图。
 * 怎么做的（和手写笔记的对应关系）
 *
 *   ① 铺画布      在车前铺一张 IPM_W × IPM_H 的方格纸，每格 IPM_REAL_MM 毫米
 *                 → 每个格子 (i,j) 都能算出它在地面上的坐标 (X, Y)
 *                 → 这一步是"设计"，笔记里没有
 *
 *   ② 地面 → 相机   P_相 = R_12 · ( P_地 − (0,0,h) )
 *                 展开就是：Yr = −sinθ·Y + cosθ·h
 *                           Zr =  cosθ·Y + sinθ·h
 *                 → 笔记第 4 页、第 8 页
 *
 *   ③ 相机 → 像素   u = F_x·(Xr/Zr) + c_x
 *                  v = F_y·(Yr/Zr) + c_y
 *                 → 笔记第 1 页（除法）+ 第 2 页（换单位、换原点）+ 第 3 页（F=α·f）
 *
 *   ④ 存表         把每格算出的 (u,v) 记下来，开机只算一次
 *                 → 因为 u、v 只跟相机参数有关，跟"这一帧拍到了什么"无关
 *
 *   ⑤ 每帧取数     俯视图第 (i,j) 格 = 源图 (u,v) 那个像素的灰度，比一下阈值
 *
 * ---------------------------------------------------------------------------
 * 注意：这是"反查"——遍历的是俯视图的格子，去源图取数。
 *       反过来（遍历源图、算它该落到哪）会出现空洞，因为远处的 1 个像素
 *       要被拉开成 5~6 个格子。
 *
 * 注意：这也叫"正投影"——从地面往像素算，深度是我们自己造的，永远不会缺。
 *       反过来（从像素往地面推）才需要深度，那要额外加"点在地面上"的假设。
 ******************************************************************************/

/*====================== 相机参数(需标定)======================*/
#define Camera_TiltAngle    17.0f   // 俯角：光轴与水平面的夹角，单位：度       
#define Camera_Height       260.0f  // 镜头光心离地高度，单位：mm（卷尺量）     

#define CAM_FX              116.46924f  // 横向像素焦距 F_x = α·f                    
#define CAM_FY              116.46924f  // 纵向像素焦距 F_y = β·f
#define CAM_CX              94.0f   // 主点列坐标 c_x          
#define CAM_CY              60.0f   // 主点行坐标 c_y         

/*====================== 俯视图参数======================*/
#define IPM_W               90      // 宽：多少列                                 
#define IPM_H               60      // 高：多少行                                 
#define IPM_REAL_MM         20      // 1 格 = 地面上的多少 mm                     
#define IPM_NEAR_MM         250     // 最下面一行离车多远，单位 mm 
#define IPM_FAR_MM          ( IPM_NEAR_MM + ( IPM_H - 1 ) * IPM_REAL_MM )

/*====================== 3. 对外接口 ======================*/
extern uint8 IPM_Image[IPM_H][IPM_W];
extern int16 IPM_L_Edge[IPM_H];                            //储存俯视图左边界
extern int16 IPM_R_Edge[IPM_H];                            //储存俯视图右边界
/* 每行"真正有数据"的列范围（含左右端点），由 IPM_Init 算好。
 * 这两条线就是相机视野的左右边界 —— 它们外面填的白是假的，
 * 寻线时必须跳过，否则会把视野边界当成赛道边线。
 * 值为 -1 表示这一行完全没有数据。 */
extern int16 IPM_Row_L[IPM_H];
extern int16 IPM_Row_R[IPM_H];

extern int16 IPM_Mid_Line[IPM_H];                          //储存俯视图中线
extern uint16 Mapping_NormalPoint1_X;			           //其他点的映射坐标
extern uint16 Mapping_NormalPoint1_Y;		               //同上
extern uint16 Mapping_NormalPoint2_X;			           //其他点的映射坐标
extern uint16 Mapping_NormalPoint2_Y;		               //同上
extern uint16 Mapping_PointA_X;	
extern uint16 Mapping_PointA_Y;
extern uint16 Mapping_PointB_X;
extern uint16 Mapping_PointB_Y;
extern uint16 IPM_Length_A;							//俯视图中的十字宽度
extern uint16 IPM_Length_B;							//同上
extern uint8 Mapping_PointA_Valid;
extern uint8 Mapping_PointB_Valid;
extern uint8 Mapping_NormalPoint1_Valid;        //当前帧该点映射有效
extern uint8 Mapping_NormalPoint2_Valid;        //当前帧该点映射有效

/*
说明：作用是建立俯视图与斜视图的映射表
*/
void IPM_Init(void);

/*
说明：作用是对逆透视的画面进行二值化
输入：大津法算出的阈值
*/
void IPM_Run(uint8 threshold);

/*
说明：将斜视图中的一个地面点映射到俯视图。
输入：gray_x / gray_y 为斜视图列、行；输出为俯视图行、列。
返回：1 表示成功，0 表示无效或超出俯视图范围，此时输出行列均为 -1。
*/
uint8 IPM_MapGrayToTop(int16 gray_x, int16 gray_y, int16 *ipm_row, int16 *ipm_col);
void IPM_FindEdge(void);

/* 调试用：把每行的有效区左右边界画成红点，用来确认"视野斜线"被识别出来了 */
void IPM_Debug_Boundary(void);
void IPM_FindMidLine(void);
void IPM_Find_LenghtAB(uint8 Vallue1, uint8 Vallue2);

/* 自检 1：有多少行的 v 落在源图 [0,120) 里，正常应该是 IPM_H（60）。
 *         返回 0 说明 Camera_Height / Camera_TiltAngle 离实际太远，表是废的。 */
uint16 IPM_CheckRows(void);

/* 自检 2：有多少格真的落在源图里。
 *         因为越近的行左右看得越窄，这个数一定小于 IPM_W×IPM_H。
 *         90×60 的配置下，正常大约 3000~4500（55%~85%）。 */
uint16 IPM_CheckCells(void);


#endif
