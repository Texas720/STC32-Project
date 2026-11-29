#include "IPM.h"
#include "zf_common_headfile.h"
#include "math.h"

#define WHITE           0xFF
#define BLACK           0x00

/* 表里的"看不见"标记。u 落在源图外面时存这个值。
 * 用 255 是因为源图只有 188 列，0~187 已经占满，255 一定不会撞上。 */
#define IPM_U_NONE      255

/*==============================================================================
 *  两张表
 *
 *  IPM_U[i][j] : 俯视图第 i 行第 j 格 → 源图第几列（0~187，255 = 看不见）
 *  IPM_V[i]    : 俯视图第 i 行     → 源图第几行（整行共用）
 *
 *  为什么 V 只要一维？
 *      v = F_y·(Yr/Zr) + c_y
 *      分子 Yr 和分母 Zr 都只由 Y 决定（见下面的②），
 *      而同一行的 Y 是同一个数 ⟹ 整行的 v 必然相同。
 *      这不是近似——公式里根本没有 j。
 *
 *  为什么 U 要二维？
 *      u = F_x·(Xr/Zr) + c_x
 *      Xr 随列号变（X_Exist = (j - 44.5)·10），所以每格都不一样。
 *      注意：其实 u 对 j 是一次函数，理论上每行只要存"起点"和"步长"两个数就够了
 *      （那就是之前的 u0 + du 版本）。这里选择每格存一个，是为了让代码和公式
 *      一一对应、方便对照检查；代价是多花 5400 字节。
 *
 *  内存：IPM_U 5400 + IPM_V 120 + IPM_Image 5400 = 10920 字节
 *============================================================================*/
static uint8 IPM_U[IPM_H][IPM_W];    //存放俯视图转变到原图对应的列数
static int16 IPM_V[IPM_H];           //存放俯视图转变到原图对应的行数

//输出
uint8 IPM_Image[IPM_H][IPM_W];       //俯视图图像


void IPM_Init(void)
{
    int16 i;
    int16 j;

    float Conversion;               //角度转弧度                              
    float ST;                       //sinθ                                    
    float CS;                       //cosθ                                    
    float Y_Exist;                  // 这一行在地面上，车前多远                 
    float X_Exist;                  // 这一格在地面上，左右偏多少               
    float Xr;                       // 相机坐标系 x                            
    float Yr;                       // 相机坐标系 y                            
    float Zr;                       // 相机坐标系 z,是光轴上的长度                  
    float u;                        // 投到源图上的列                          
    float v;                        // 投到源图上的行                          
    int16 increase_U;               // u 四舍五入后的整数列                    

    //转化为弧度
    Conversion = Camera_TiltAngle * 0.0174532925f;

    ST = sin(Conversion);
    CS = cos(Conversion);

    /*
    地面点在地面系里是 (0, Y, 0)。
    先平移到"以光心为原点"：(0, Y, −h)
    再乘 R_12 =  ⎡1    0     0  ⎤
                ⎢0  −sinθ −cosθ⎥
                ⎣0   cosθ −sinθ⎦
    */

    for (i = (IPM_H - 1); i >= 0; i--)
    {
 
        Y_Exist = (float)IPM_NEAR_MM + (float)IPM_REAL_MM * (float)(IPM_H - 1 - i);


        Yr = (-ST * Y_Exist) + (CS * Camera_Height);
        Zr = ( CS * Y_Exist) + (ST * Camera_Height);

        //转换单位
        v = (CAM_FY * Yr) / Zr + CAM_CY;

        /* +0.5 再取整 = 四舍五入（直接截断会让正数整体偏小半个像素） */
        IPM_V[i] = (int16)(v + 0.5f);

        for (j = 0; j < IPM_W; j++)
        {
            //这一格在地上左右偏多少
            X_Exist = ((float)j - (float)(IPM_W - 1) * 0.5f) * (float)IPM_REAL_MM;
            Xr = X_Exist;
            u = (CAM_FX * Xr) / Zr + CAM_CX;
            increase_U = (int16)(u + 0.5f);
            if (increase_U >= 0 && increase_U < MT9V03X_W)
            {
                IPM_U[i][j] = (uint8)increase_U;      //储存当前行的X值映射到原图像的X值
            }
            else
            {
                IPM_U[i][j] = IPM_U_NONE;               //超出映射范围，无效
            }
        }
    }
}
 

/*
说明：输入值为计算好的灰度值
*/
void IPM_Run(uint8 threshold)
{
    uint16 i;
    uint16 j;
    int16  Get_V;   //转换到原图时，对应的行
    uint8  Get_U;   //转化到原图时，对应的列
    uint8 *src;     //原图第Get_V行的首地址
    uint8 *dst;     //俯视图里第i行的首地址

    for (i = 0; i < IPM_H; i++)
    {
        dst = &IPM_Image[i][0];   //取得第i行的起始地址

        Get_V = IPM_V[i];         //获取映射到原图的行位置

        //整行都在源图外面：直接填白，跳过这一行
        if (Get_V < 0 || Get_V >= MT9V03X_H)
        {
            //从当前地址开始，往后把这一行的像素全部置1
            for (j = 0; j < IPM_W; j++)
            {
                *(dst + j) = WHITE;      
            }
            continue;
        }

        //整行都落在源图的同一行上，所以指针只取一次，内层只挪列 
        src = &mt9v03x_image[Get_V][0];             //初值为该行第一个像素点地址

        for (j = 0; j < IPM_W; j++)
        {
            Get_U = IPM_U[i][j];     //获取映射到该行的列位置

            if (Get_U != IPM_U_NONE)
            {
                *(dst + j) = (*(src + Get_U) > threshold) ? WHITE : BLACK;
                //*(src + Get_U)意味取出从Get_V行第一个像素开始，向后移动Get_U个字节的值
            }
            else
            {
                /* 视野外一定要填白。
                 * 填黑会被 Find_Edge 当成赛道黑线，左右边线全乱——这是最容易踩的坑。 */
                dst[j] = WHITE;
            }
        }
    }
}

/*==============================================================================
 *  自检 1：有多少行的 v 落在源图里
 *============================================================================*/
uint16 IPM_CheckRows(void)
{
    uint16 i;
    uint16 n = 0;

    for (i = 0; i < IPM_H; i++)
    {
        if (IPM_V[i] >= 0 && IPM_V[i] < MT9V03X_H)
        {
            n++;
        }
    }

    return n;
}

/*==============================================================================
 *  自检 2：有多少格落在源图里
 *============================================================================*/
uint16 IPM_CheckCells(void)
{
    uint16 i;
    uint16 j;
    uint16 n = 0;

    for (i = 0; i < IPM_H; i++)
    {
        for (j = 0; j < IPM_W; j++)
        {
            if (IPM_U[i][j] != IPM_U_NONE)
            {
                n++;
            }
        }
    }

    return n;
}

/*==============================================================================
 *  调试用：把俯视图画到屏幕上
 *
 *  因为 IPM_Image 已经是 [行][列]，可以直接交给 tft180_show_gray_image，
 *  不需要转置、也不需要逐点打（那样要 5400 次，很慢）。
 *
 *  这里传 threshold = 127：
 *      IPM_Image 里只有 0x00 和 0xFF，比 127 大的就是白，小的就是黑。
 *
 *  正常应该看到：
 *    · 中间一条竖直的白带（赛道）
 *    · 两侧有黑线，且两条黑线是竖直的、相互平行、间距处处相等
 *    · 最下面几行两侧是纯白（相机近距离看不到那么宽，属于正常）
 *
 *  如果看到梯形 / 菱形 / 歪的，回去查 h、θ、yaw。
 *============================================================================*/
void IPM_Debug_Show(uint16 x0, uint16 y0)
{
    tft180_show_gray_image(x0, y0,
                           IPM_Image[0],        /* 首地址，行优先 */
                           IPM_W, IPM_H,        /* 源图宽、高 */
                           IPM_W, IPM_H,        /* 屏幕上的宽、高（1:1） */
                           127);                /* 二值化的阈值 */
}
