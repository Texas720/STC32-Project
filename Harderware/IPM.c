#include "zf_common_headfile.h"
#include "Element.h"
#include "Gray.h"
#include "IPM.h"
#include "math.h"

#define WHITE           0xFF
#define BLACK           0x00

/* 表里的"看不见"标记。u 落在源图外面时存这个值。
 * 用 255 是因为源图只有 188 列，0~187 已经占满，255 一定不会撞上。 */
#define IPM_U_NONE      255

// 左侧方向偏移
static const int8 IPM_LX_Plus[8] = { 1,  1,  0, -1, -1, -1,  0,  1};
static const int8 IPM_LY_Plus[8] = { 0, -1, -1, -1,  0,  1,  1,  1};
//右侧方向偏移
static const int8 IPM_RX_Plus[8] = {-1, -1,  0,  1,  1,  1,  0, -1};
static const int8 IPM_RY_Plus[8] = { 0, -1, -1, -1,  0,  1,  1,  1};

//俯视图的赛道半宽
static uint8 IPM_HalfWidth = 12; //换算成实际为24cm

//运行时修改的数据
int16 IPM_L_Edge[IPM_H];                            //储存俯视图左边界
int16 IPM_R_Edge[IPM_H];                            //储存俯视图右边界
int16 IPM_Mid_Line[IPM_H];							//储存中线
uint8 IPM_NOFind_DiffFlagL = 0;						//假如置1 ，表示丢线
uint8 IPM_NOFind_DiffFlagR = 0;						//假如置1 ，表示丢线
uint16 IPM_Length_A  = 0;							//俯视图中的十字宽度
uint16 IPM_Length_B  = 0;							//同上

//反映射后点的坐标
uint16 Mapping_PointA_X = 0;	
uint16 Mapping_PointA_Y = 0;
uint16 Mapping_PointB_X = 0;
uint16 Mapping_PointB_Y = 0;
uint16 Mapping_NormalPoint1_X = 0;			//其他点的映射坐标
uint16 Mapping_NormalPoint1_Y = 0;			//同上
uint16 Mapping_NormalPoint2_X = 0;			//其他点的映射坐标
uint16 Mapping_NormalPoint2_Y = 0;			//同上
uint8 Mapping_PointA_Valid = 0;             //当前帧A点映射有效
uint8 Mapping_PointB_Valid = 0;             //当前帧B点映射有效
uint8 Mapping_NormalPoint1_Valid = 0;        //当前帧该点映射有效
uint8 Mapping_NormalPoint2_Valid = 0;        //当前帧该点映射有效


//外部引用
extern uint8 RE_State;                                 //用于查看Cross_State
extern uint8 Temp_AorBLose;                            //用于暂存是哪边丢失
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
    float Y_Exist;                  // 这一行在地面上距离镜头多远               
    float X_Exist;                  // 这一格在地面上，左右偏多少               
    float Xr;                       // 相机坐标系 x                            
    float Yr;                       // 相机坐标系 y                            
    float Zr;                       // 相机坐标系 z,是光轴上的长度                  
    float u;                        // 投到源图上的列                          
    float v;                        // 投到源图上的行                          
    int16 increase_U;               // 四舍五入后的整数列                    

    //转化为弧度
    Conversion = Camera_TiltAngle * 0.0174532925f;

    memset(IPM_Mid_Line, -1, sizeof(IPM_Mid_Line));  //首帧之前中线无效，避免转向环使用默认零值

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


/*
说明：将斜视图（GRAY_W × GRAY_H）中的一个地面点映射到俯视图。
输入：gray_x / gray_y 为斜视图的列、行。
输出：ipm_row / ipm_col 为俯视图的行、列。
返回：1 表示映射成功，0 表示射线无效或落出俯视图。
注意：当前下采样取原图的偶数行列，因此原图坐标为 (2 × gray_x, 2 × gray_y)。
*/
uint8 IPM_MapGrayToTop(int16 gray_x, int16 gray_y, int16 *ipm_row, int16 *ipm_col)
{
    float Conversion;
    float ST;
    float CS;
    float Xn;
    float Yn;
    float D;
    float Ground_X;
    float Ground_Y;
    float Row;
    float Col;
    int16 Row_Int;
    int16 Col_Int;

    *ipm_row = -1;
    *ipm_col = -1;

    if(gray_x < 0 || gray_x >= GRAY_W || gray_y < 0 || gray_y >= GRAY_H)
    {
        return 0;
    }

    Xn = ((float)gray_x * 2.0f - CAM_CX) / CAM_FX;
    Yn = ((float)gray_y * 2.0f - CAM_CY) / CAM_FY;

    Conversion = Camera_TiltAngle * 0.0174532925f;
    ST = sin(Conversion);
    CS = cos(Conversion);

    /* 射线与地面相交：D <= 0 表示交点不在相机前方。 */
    D = ST + CS * Yn;
    if(D <= 0.000001f)
    {
        return 0;
    }

    Ground_X = Camera_Height * Xn / D;
    Ground_Y = Camera_Height * (CS - ST * Yn) / D;

    Row = (float)(IPM_H - 1) - (Ground_Y - (float)IPM_NEAR_MM) / (float)IPM_REAL_MM;
    Col = Ground_X / (float)IPM_REAL_MM + (float)(IPM_W - 1) * 0.5f;

    /* 先限制浮点范围，再取整，避免异常坐标转换时溢出。 */
    if(Row < 0.0f || Row > (float)(IPM_H - 1) ||
       Col < 0.0f || Col > (float)(IPM_W - 1))
    {
        return 0;
    }

    Row_Int = (int16)(Row + 0.5f);
    Col_Int = (int16)(Col + 0.5f);

    if(Row_Int < 0 || Row_Int >= IPM_H || Col_Int < 0 || Col_Int >= IPM_W)
    {
        return 0;
    }

    *ipm_row = Row_Int;
    *ipm_col = Col_Int;
    return 1;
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


/*
说明：用于在俯视图中寻找边界点，在IPM_Run函数之后再调用
*/
void IPM_FindEdge(void)
{
    int16  LH;			//当前行号
	int16  LW;			//当前边界列号
	int16  RH;
	int16  RW;
	uint8  Lfound;		// 置0 ，表示进入丢线逻辑
	uint8  Rfound;
	int16  LastX_L;		//上一个边界点
	int16  LastY_L;
	int16  LastX_R;
	int16  LastY_R;
	int16  step;		//步数计数
	int16  step1;
	int16  nx;
	int16  ny;
	int16  y;
	int16  r;
	int16  x_right;
	int16  x_left;
	uint8  re_found;	//重新找到线的标志位
	uint8  Fake_Edge = 0;   //如果是在边界点处向上延伸得到的LX，那么这个标志位置1
	int16  i;
	int16  j;


	/*===================把储存边界点的数组全部置为-1，防止中线错误出现=====================*/
	memset(IPM_L_Edge, -1, sizeof(IPM_L_Edge));
	memset(IPM_R_Edge, -1, sizeof(IPM_R_Edge));

	/*========================================左侧寻线=========================================*/
	LH = IPM_H - 1;		//当前行号
	LW = 0;					//当前边界列号
	IPM_NOFind_DiffFlagL = 0;	//每帧开始时清除丢线标志
	Lfound = 1;				// 置0 ，表示进入丢线逻辑
	//找第一个边界


	//寻找初始有意义的行(逆透视过后，有些行超出视角，那这一行全白)
	for(i = (IPM_H - 1); i > 0; i --)
	{
		if(IPM_V[i] < 0 || IPM_V[i] >= MT9V03X_H)
		{
			continue;
		}
		else
		{
			LH = i;
			break;
		}
	}

	for(i = IPM_W / 2; i > 0 ; i --)
	{

		if(IPM_Image[LH][i] == WHITE && IPM_Image[LH][i - 1] == BLACK && IPM_U[LH][i] != IPM_U_NONE)
		{
			LW = i;
			Fake_Edge = 0;
			break ;
		}
		else if(i == 1)
		{
			Lfound = 0;
			Fake_Edge = 1;			//底边没找到：本行不写值，但继续向上搜索，由丢线重搜找回真实边界
		}
	}

	LastX_L = 0;
	LastY_L = 0;
	step = 0;

	while(LH >= 0 && IPM_NOFind_DiffFlagL == 0 && step < 400)
	{

		tft180_draw_point(LW, LH, RGB565_GREEN);
		if(Fake_Edge != 1)
		{
			IPM_L_Edge[LH] = LW;			// 角标是行数，内容是列数
		}
		
		step++;
		Lfound = 0;

		//假如爬到图像边缘并且图像上方是白色，那么向上延伸即可
		if(LW <= 2 && LH >= 3 && (IPM_Image[LH - 1][LW] == WHITE || IPM_Image[LH - 3][LW] == WHITE))//检测上方是否为白色像素
		{
			LastX_L = LW;
			LastY_L = LH;
			LH = LH - 1;
			Fake_Edge = 1;               //虚假的边界
			Lfound = 1;
		}

		//逆时针搜索
		if(Lfound == 0)
		{
			for(i = 0; i < 8; i++)       //设置寻找点的坐标偏移
			{
				nx = LW + IPM_LX_Plus[i];
				ny = LH + IPM_LY_Plus[i];

				//越界检查；同时跳过视野外（那里是填的白，不是赛道）
				if(nx < 1 || nx >= IPM_W || ny < 0 || ny >= IPM_H
				   || IPM_U[ny][nx] == IPM_U_NONE)
				{
					continue;
				}
				//不返回上一个点，防止两个点之间来回震荡
				if(nx == LastX_L && ny == LastY_L)
				{
					continue;
				}

				if((IPM_Image[ny][nx] == WHITE && IPM_Image[ny][nx - 1] == BLACK)
					 || (ny < IPM_H - 1 && (IPM_Image[ny][nx] == WHITE && IPM_Image[ny + 1][nx] == BLACK) ) )//针对横向的边界判断,(此时，只检测下边界，上边界舍弃)
				{
					LastX_L  = LW;
					LastY_L  = LH;
					LW = nx;
					LH = ny;
					Lfound = 1;
					Fake_Edge = 0;
					break ;
				}
			}
		}

		//八邻域找不到，那么在当前点的左右两边分别向外找3个像素
		if(Lfound == 0 && LH > 0)
		{
			y = LH ;
			for(r = 2; r <= 3 && !Lfound; r++)
			{
				x_right = LW + r;
				x_left  = LW - r;

				if( x_left < 1 || x_right >= IPM_W ||
					IPM_U[LH][x_left] == IPM_U_NONE || IPM_U[LH][x_right] == IPM_U_NONE)
				{
					continue;
				}
				if(x_right >= 2 && x_right < IPM_W- 1 &&
				   IPM_Image[y][x_right] == WHITE && IPM_Image[y][x_right - 1] == BLACK)
				{
					LastX_L = LW;
					LastY_L = LH;
					LW = x_right;
					LH = y;
					IPM_L_Edge[LH] = LW;		// 角标是行数，内容是列数
					Fake_Edge = 0;
					Lfound = 1;
					break ;
				}
				if(x_left >= 2 && x_left < IPM_W - 1 &&
				   IPM_Image[y][x_left] == WHITE && IPM_Image[y][x_left - 1] == BLACK)
				{
					LastX_L = LW;
					LastY_L = LH;
					LW = x_left;
					LH = y;
					IPM_L_Edge[LH] = LW;		// 角标是行数，内容是列数
					Fake_Edge = 0;
					Lfound = 1;
					break ;
				}
			}
		}

		//丢线逻辑
		if(Lfound == 0)
		{
			IPM_NOFind_DiffFlagL = 1;		//丢线
			re_found = 0 ;				//重新找到线的标志位

			//进入丢线逻辑，从最后一次找到边界的位置向上找
			for (i = LH - 1 ; i >= 0 && re_found == 0; i--)
			{
				//横向方向寻找
				for (j = IPM_W / 2 ; j >= 1; j--)
				{
					if (IPM_U[i][j] != IPM_U_NONE
						&& ((IPM_Image[i][j] == WHITE && IPM_Image[i][j - 1] == BLACK)
						|| (i > 0 && IPM_Image[i][j] == WHITE && IPM_Image[i - 1][j] == BLACK)))
					{
						LW = j;
						LH = i;
						IPM_L_Edge[LH] = LW;
						IPM_NOFind_DiffFlagL = 0 ;
						Fake_Edge = 0;
						re_found = 1 ;
						break ;
					}
				}
			}
		}
	 }

	//重置
	LH = IPM_H - 1;

	/*===================右侧寻线==================*/
	RH = IPM_H - 1;		//当前行号
	RW = IPM_W - 1;        //底边没有找到，那么初始值应该设置为最右侧					
	IPM_NOFind_DiffFlagR = 0;	//每帧开始时清除丢线标志
	Rfound = 1;				//置0，表示进入丢线逻辑

	for(i = (IPM_H - 1); i > 0; i --)
	{
		if(IPM_V[i] < 0 || IPM_V[i] >= MT9V03X_H)
		{
			continue;
		}
		else
		{
			RH = i;
			break;
		}
	}

	//找第一个边界
	for(i = IPM_W / 2; i <= IPM_W - 2 ; i ++)
	{
		if(IPM_Image[RH][i] == WHITE && IPM_Image[RH][i + 1] == BLACK && IPM_U[RH][i] != IPM_U_NONE)
		{
			RW = i;
			Fake_Edge = 0; 
			break ;
		}
		else if(i == IPM_W - 2)
		{
			Rfound = 0;
			Fake_Edge = 1;			//底边没找到：本行不写值，但继续向上搜索，由丢线重搜找回真实边界
		}
	}
	
	LastX_R = 0;
	LastY_R = 0;
	step1 = 0;
	
	while(RH >= 0 && IPM_NOFind_DiffFlagR == 0 && step1 < 400)
	{
		tft180_draw_point(RW, RH, RGB565_CYAN);  //青色
		if(Fake_Edge != 1)
		{
			IPM_R_Edge[RH] = RW;
		}
		step1++;
		Rfound = 0;		//初始时，清零，保证逻辑可以正常进入

		//爬到图像右边界且上方是白色,贴着图像边缘直接向上延伸
		if(RW >= IPM_W - 3 && RH >= 3 && (IPM_Image[RH - 1][RW] == WHITE || IPM_Image[RH - 3][RW] == WHITE))
		{
			LastX_R = RW;
			LastY_R = RH;
			RH = RH - 1;
			Fake_Edge = 1;
			Rfound = 1;
		}

		//顺时针搜索
		if(Rfound == 0)
		{
			for(i = 0; i < 8; i++)
			{

				nx = RW + IPM_RX_Plus[i];
				ny = RH + IPM_RY_Plus[i];

				//越界检查
				if(nx < 1 || nx >= IPM_W - 1 || ny < 0 || ny >= IPM_H
				   || IPM_U[ny][nx] == IPM_U_NONE)
				{
					continue;
				}
				//不返回上一个点，防止两个点之间来回震荡
				if(nx == LastX_R && ny == LastY_R)
				{
					continue;
				}

				if((IPM_Image[ny][nx] == WHITE && IPM_Image[ny][nx + 1] == BLACK)
					 ||( ny < IPM_H - 1 && (IPM_Image[ny][nx] == WHITE  &&  IPM_Image[ny + 1][nx] == BLACK) ) )
				{
					LastX_R  = RW;
					LastY_R  = RH;
					RW = nx;
					RH = ny;
					IPM_R_Edge[RH] = RW;
					Fake_Edge = 0;
					Rfound = 1;
					break ;
				}
			}
		}

		//八邻域找不到，那么在当前点的左右两边分别向外找3个像素
		if(Rfound == 0 && RH > 0)
		{
			y = RH;
			for(r = 2; r <= 3 && !Rfound; r++)
			{
				x_right = RW + r;
				x_left  = RW - r;
				
				if( x_left < 1 || x_right >= IPM_W ||
					IPM_U[RH][x_left] == IPM_U_NONE || IPM_U[RH][x_right] == IPM_U_NONE)
				{
					continue;
				}

				if(x_right >= 2 && x_right < IPM_W - 1 &&
				   IPM_Image[y][x_right] == WHITE && IPM_Image[y][x_right + 1] == BLACK)
				{
					LastX_R = RW;
					LastY_R = RH;
					RW = x_right;
					RH = y;
					IPM_R_Edge[RH] = RW;
					Fake_Edge = 0;
					Rfound = 1;
					break ;
				}
				if(x_left >= 2 && x_left < IPM_W - 1 &&
				   IPM_Image[y][x_left] == WHITE && IPM_Image[y][x_left + 1] == BLACK)
				{
					LastX_R = RW;
					LastY_R = RH;
					RW = x_left;
					RH = y;
					IPM_R_Edge[RH] = RW;
					Fake_Edge = 0;
					Rfound = 1;
					break ;
				}
			}
		}

		if(Rfound == 0 )
		{
			IPM_NOFind_DiffFlagR = 1;		//丢线
			re_found = 0;				//重新找到线的标志位
			for(i = RH - 1 ; i >= 0 && re_found == 0; i--)
			{
				for(j = IPM_W / 2 ; j <= IPM_W - 2 ; j++)
				{
					if (IPM_U[i][j] != IPM_U_NONE
						&& ((IPM_Image[i][j] == WHITE && IPM_Image[i][j + 1] == BLACK)
							|| (i > 0 && IPM_Image[i][j] == WHITE && IPM_Image[i - 1][j] == BLACK)))
					{
						RW = j;
						RH = i;
						IPM_R_Edge[RH] = RW;
						Fake_Edge = 0;
						IPM_NOFind_DiffFlagR = 0 ;
						re_found = 1 ;	//重新找到线
						break ;
					}
				}
			}
		}
     }

	//重置
	RH = IPM_H - 1;
}

/*
说明：该函数用于计算在俯视图中十字路口宽度，在重映射函数内部调用
输入：分别为重映射的A,B点是否有效的标志位，这个标志位在函数Mapping_Point_To_IPM中
*/
void IPM_Find_LenghtAB(uint8 Vallue1, uint8 Vallue2)
{
	uint16 i;
	uint16 j;
	uint16 CY = 0;
	uint16 DY = 0;

	IPM_Length_A = 0;
	IPM_Length_B = 0;

	if(Vallue1 == 1 && Mapping_PointA_X > 0 && Mapping_PointA_X < IPM_W && Mapping_PointA_Y < IPM_H)
	{
		for(i = Mapping_PointA_Y; i > 1; i --)
		{
			if(IPM_Image[i][Mapping_PointA_X - 1] == WHITE && IPM_Image[i - 2][Mapping_PointA_X - 1] == BLACK)
			{
				CY = i - 1;
				IPM_Length_A = Mapping_PointA_Y - CY;
				break;
			}
		}
	}
	if(Vallue2 == 1 && Mapping_PointB_X + 1 < IPM_W && Mapping_PointB_Y < IPM_H)
	{
		for(j = Mapping_PointB_Y; j > 1; j --)
		{
			if(IPM_Image[j][Mapping_PointB_X + 1] == WHITE && IPM_Image[j - 2][Mapping_PointB_X + 1] == BLACK)
			{
				DY = j - 1;
				IPM_Length_B = Mapping_PointB_Y - DY;
				break;
			}
		}
	}
}


void IPM_FindMidLine()
{
	int16 i;

	memset(IPM_Mid_Line, -1, sizeof(IPM_Mid_Line));

    for(i = IPM_H - 1 ; i >= 0 ; i --)
	{
		if(IPM_L_Edge[i] >= 0 && IPM_R_Edge[i] > 0 )						//假如，左右两边都可以找到边界（左边界贴在图像第0列也是合法的）
		{
			IPM_Mid_Line[i] = (IPM_L_Edge[i] + IPM_R_Edge[i]) >> 1;
		}
		else if(RE_State == Cross_State_OnlyA && Mapping_NormalPoint1_Valid == 1 && IPM_L_Edge[i] >= 0 && i >= Mapping_NormalPoint1_Y)      
		{
			IPM_Mid_Line[i] = IPM_L_Edge[i] + IPM_HalfWidth;			//OnlyA：左侧为人为补出的边界，右侧丢线时用半宽兜底
			// Mid_Line[i] = (L_Edge[i] + GRAY_W) >> 1;					//OnlyA：左侧为人为补出的边界，右侧丢线时用半宽兜底
			if(IPM_Mid_Line[i] >= IPM_W)
			{
				IPM_Mid_Line[i] = -1;                                   //超出边界，失效
			}
		}
		else if(RE_State == Cross_State_OnlyB && Mapping_NormalPoint2_Valid == 1 && IPM_R_Edge[i] >= 0 && i >= Mapping_NormalPoint2_Y )
		{
			IPM_Mid_Line[i] = IPM_R_Edge[i] - IPM_HalfWidth;
			// Mid_Line[i] = R_Edge[i] >> 1;
			if(IPM_Mid_Line[i] <= 0)
			{
				IPM_Mid_Line[i] = -1;                                   //超出边界，失效
			}
		}
		else if(IPM_R_Edge[i] < 0 && IPM_L_Edge[i] >= 0)					//右侧丢线且左侧有效（含左边界贴第0列）
		{
			if(i >= IPM_H - 10)
			{ 
				IPM_Mid_Line[i] = (IPM_L_Edge[i] + IPM_W) >> 1; 
			}			
		}
		else if(IPM_L_Edge[i] <= 0 && IPM_R_Edge[i] > 0)					//左侧丢线且右侧有效
		{
			if(i >= IPM_H - 10)
			{
				IPM_Mid_Line[i] = IPM_R_Edge[i] >> 1;
			}
		}
		
		if(IPM_Mid_Line[i] >= 0 )										//左右都丢线时为-1，不画，防止画到界外
		{
			tft180_draw_point(IPM_Mid_Line[i], i, 0xF800 );				// 坐标为下采样后的坐标，可直接显示
		}
	}
}



