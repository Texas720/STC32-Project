#include "zf_common_headfile.h"
#include <string.h>
#include "Gray.h"
#include "Element.h"
#include "IPM.h"
#include "IPMStateMachine.h"


#define IPM_Key_Row (IPM_H - 5)
/*
说明：用于在俯视图对十字元素进行处理
*/
void IPM_Cross_Element_Handling(void)
{   
    switch (RE_State)
    {
    case IPM_Cross_State_Normal:
        IPM_Cross_State_Normal_Action();
        break;
    
    case IPM_Cross_State_ABExist:
        IPM_Cross_State_ABExist_Action();
        break;

    case IPM_Cross_State_ABLost:
        /* code */
        break;

    case IPM_Cross_State_OnlyA:
        IPM_Cross_State_OnlyA_Action();
        break;

    case IPM_Cross_State_OnlyB:
        /* code */
        break;

    default:
        break;
    }
}



void IPM_Cross_State_Normal_Action(void)              //无十字状态的响应
{
    //这里啥都没有，但是我们可以欣赏一下德克萨斯
    /*
        Copied!
       /ᐠ 𓏵マ
   ≽(..◜ᴗ◝..)≼
       /  ◠ ◠ \ノ
    */


   /*
        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%**%*:*@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%=%@@*-:%%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@*#%@@@=--:%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%=%@@@@%----.%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
        @@@@@@@@@%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%=%@@@@@%-----:%%@@@@@@@@@@@@@@@@%%%@@@@@@@@@@@@
        @@@@@@@@@%.:::::::::::::::::::::::::::::::::::::::::::::::::::::.....:%%@@@@@@+----- ....::.........::.-%%@@@@@@@@@@@
        @@@@@@@@@%:=========================================================.%%%@@@@@@*------.================:-%%@@@@@@@@@@@
        @@@@@@@@@%:===========================================----:::..........:-+*#%%%:------.===============:-%%@@@@@@@@@@@
        @@@@@@@@@%:=====:..::--=======================-::::----------------------------:.::---:.-=============:-%%@@@@@@@@@@@
        @@@@@@@@@%:=====:.------::..-============:.:----------------------------------------:.::.-============:-%%%@@@@@@@@@@
        @@@@@@@@@%:=====-.------------::..  .:.-------------------------------------------------. :===========:---%%@@@@@@@@@
        @@@@@@@@@%:======.=--------------::.:----------------------------------------------------: :==========:.*#-%%@@@@@@@@
        @@@@@@@@@%:======:#*:-----------:.---------------------------------------------------------:.=========:+###=+%%@@@@@@
        @@@@@@@@@%:======-+%%+:-------:=------------------------------------------------------------=.======-:#######-*%@@@@@
        @@@@@@@@@%:=======.%@@%*.-----%:-------------------------------------------------------------+.=====-.-#####=*%%@@@@@
        @@@@@@@@@%:=======.*@@@@%%#:*%+--------------------------------------------------------------:=.======:.=##=*%%@@@@@@
        @@@@@@@@@%:========-%%@@@%=#%%%:-------------------------------------------------------------:%+.=====:-%-*+%@@@@@@@@
        @@@@@@@@@%:========:%%%@%+%@@%%#------------:--------------.--------------: -----------------%%%::====:-%#-%@@@@@@@@@
        @@@@@@@@@%:========-=%%%=%%@@@@%%%%---------:---------------:--------------- :------------#:#%%%%.-===:-%%@@@@@@@@@@@
        @@@@@@@@@%:=========.%%%*%@@@@@@@@%%:%%*----:*-------------- ---------------- ----------.+%-*%@@%* ===:-%%@@@@@@@@@@@
        @@@@@@@@@%:=========-*%-%%%@@@@@@@%+-%%-----:-%#+-----------..-------:-------::---------.=%==%@@@%.-==:-%%@@@@@@@@@@@
        @@@@@@@@@%:==========:#-%@%%@@@@@@%=+%%:-----.%@%==%----------.-------.-----------------.-%+=%%@@%+:==:-%%@@@@@@@@@@@
        @@@@@@@@@%:==========- %%%%%%%%%@%%-+%%: ---- #%%+-%=--------:+:------.-------:---------::%+-%%@@%#:==:-%%@@@@@@@@@@@
        @@@@@@@@@%:===========:%%%%%+%%%%%%:#%*-*:---:+%%%:**---------*=.------ -------:--------::%*-%%%%%%:==:-%%@@@@@@@@@@@
        @@@@@@@@@%:===========.%%%%##%@@@@#:%%=-*-----.*%------------:***.::::-..------.--------::+=-=+*%%%:==:-%%@@@@@@@@@@@
        @@@@@@@@@%:===========.%%%%=-:----------**:---..-------------::##*+.----:.----- --------:---------#.==:-%%@@@@@@@@@@@
        @@@@@@@@@%:===========:%+-----:---------*#*.-.:.::------------ #%%#*- :-- .:---.--------:----------:-=:-%%@@@@@@@@@@@
        @@@@@@@@@%:===========-+-.:--:-:---:..-:#%%*---- :.-----------.*##*-.        .-.:-------.----------:-=:-%%@@@@@@@@@@@
        @@@@@@@@@%:============:::-=.:--:-------+%%%#*==*:: ---------..:+#%%%-::::::: *.:-------.:---------.-=:-%%@@@@@@@@@@@
        @@@@@@@@@%:=============.-==---:.:::--:.     .:::  :=.---------:%%# :::----::.:.=-------.:--------- -=:-%%@@@@@@@@@@@
        @@@@@@@@@%:==============-==------ .#%%%#:------:: %.%%%- :----:#%+ ::::-=***-:.=-------.:--------- :=:-%%@@@@@@@@@@@
        @@@@@@@@@%:==============--=-------:%%*.:::::::-::.=%%%%%%%%%%%#%%# *********-:.+-------..--------- :=:-%%@@@@@@@@@@@
        @@@@@@@@@%:==============-:+------- #%*.:::::-==+*= %%%%%%%%%%%%%%% +********-: +-------..--------- .=:-%%@@@@@@@@@@@
        @@@@@@@@@%:==============-.#------- =%% **********+ #%%%%%%%%%%%%%%*-********-: +-------.: -------:. =:-%%@@@@@@@@@@@
        @@@@@@@@@%:======:.======- %------ =***= *********+ %%%%%%%%%%%%%%%%=##********-+-------.:::------:: =:-%@@@@@@@@@@@@
        @@@@@@@@@%:=====--#:-====-.**----- +*****.+****++=-*%%%%%%%%%%%%%%%%%#******+*=#=-------:--::-----.:.::-%%@@@@@@@@@@@
        @@@@@@@@@%:=====-###*:===-#:%-----:.********#%%%%%%%%%%%%%%%%%%%%%%%%#***+***+.%-------::---::---:.:: :-%%@@@@@@@@@@@
        @@@@@@@@@%:===-:######* =-#.*+------ -****+*#%%%%%%%%%%%%#=%%%%%%%%%%%#****+  :#------- ------.:::.::..-%%@@@@@@@@@@@
        @@@@@@@@@%:==..*######-==-#.:%=-------. -**%%%%%%%%%%%%%*-*%%%%%%%%%%%%+  .:  %=------..------- ::.::: -%%@@@@@@@@@@@
        @@@@@@@@@%:=====-.+##--=-*+- -%:--------..   -**###%%%=-#%%%%%%%%%#+ .:::::.:=%------..::-------.::.::.:%%@@@@@@@@@@@
        @@@@@@@@@%:========:#:==:%--::+#---------....::::...:-:..:....:.:.....::::.: %#-----:.:::--------:..:::::%%@@@@@@@@@@
        @@@@@@@@@%:=========.-=-*#--:..+#---------: ..::::--:::: ::::::::::::.::. .:%%=----.:.-: ----------: :::=-=%%%@@@@@@@
        @@@@@@@@@%:============:%=--:..:=#---------:.:::#*:::: :::::::::::::::: :: %%+---. : --:.:-----------  .:-%%= #%@@@@@
        @@@@@@@@@%:===========-%+-..::.:::*---------- :::::::..:::::::::::::::.: .%#:..--:..---:..--------------%%%%@%@@@@@@@
        @@@@@@@@@%:=========-+*=--.:::...--:----------:.::::.-::..:::::::::.-:.-. :::::-- .-----.:.------------++*%%@@@@@@@@@
        @@@@@@@@@%:======-:--====:::::.-.:----..--------.:: *::.+#.:::::::::#%##- .:::::--------.::.------------+%=#%@@@@@@@@
        @@@@@@@@@%:=============.::::::--.-----.----:.....:: %%-:-:+%+#+**#*****=.::::::--------.:::.:-----------=%%=+%%%%@@@
        @@@@@@@@@%:============.:::::.---------.-----::::::. %%@%%=---:*%%%@@@@@+ :::::::--------.::::.:::---------=##*=+%@@@
        @@@@@@@@@%:==========:.:::::----------:.----::::::. =%@@%%%%%--:-:-+%%%%+..::::::--------::::::::====-:-##%%%%%%@@@@@
        @@@@@@@@@%:========:.:::::.+*---------::---::::::: .+@@@@@@@@=*%+*::----=. :::::::--------:.::::::.===:-%%@@@@@@@@@@@
        @@@@@@@@@%:==============:%#---------::.-----:::: ..#@@@@@@@@=+%+%%%%#--+:..::::---:------+- :::::::.-:-%%@@@@@@@@@@@
        @@@@@@@@@%:============:*%%----------.:.----:::::.: %@@@@@@@@=+%=#*=:--==-: :::::---------:#*-====--::.-%%@@@@@@@@@@@
        @@@@@@@@@%**********-:#%%*----------.::---:::::: :: %%%%%%%+=::---::=+#%+:: ::::::----------%%+:*******#%@@@@@@@@@@@@
        @@@@@@@@@@@@@@@@@@@%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@@@@@@@@@@@@@@
        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  
   */


}





/*=========A,B点均存在时的响应============*/
uint8 IPM_Cross_State_ABExist_Action(void)             
{   
    uint8 i;
    uint8 j;

    if(Mapping_PointA_Valid == 1 && Mapping_PointB_Valid == 1)         //首先判断A,B点是否有效
    {
        for(i = Mapping_PointA_Y; i > 0 && i >= IPM_Length_A; i --)
        {
            IPM_L_Edge[i] = Mapping_PointA_X;
        }

        for(j = Mapping_PointB_Y; j > 0 && j >= IPM_Length_B; j --)
        {
            IPM_R_Edge[j] = Mapping_PointB_X;
        }
    }
    else
    {
        return 1 ;                                                    //不满足则退出该次补线
    }
    
    return 0;
}


/*=========只有A点的响应=========*/
uint8 IPM_Cross_State_OnlyA_Action(void)
{
    uint16 j;
    int16  Base_X = 0;          //补线锚点坐标
    int16  Base_Y = 0;          //补线锚点坐标
    int16  Lx_Plus = 0;
    uint8  Out_Flag = 0;
    int16  State4_KL     = 0;                     //缓存左侧补线斜率
    uint8  E_SlopeValid  = 0;                     //E侧斜率是否成功算出过

	if(Mapping_PointA_Valid == 0 )
	{
		return 1;                               //映射无效时退出本次单侧补线
	}


    if(Mapping_NormalPoint1_Valid == 1)             //E点映射有效
    {
        
        if(IPM_L_Edge[IPM_Key_Row] > 0)                    //优先使用俯视图底行真实左边界
        {
            Base_X = IPM_L_Edge[IPM_Key_Row];
            Base_Y = IPM_Key_Row;
        }
        else if(Mapping_PointA_X != 0 && Mapping_PointA_Y != 0 && Mapping_PointA_Y > Mapping_NormalPoint1_Y)             //基准行不存在，使用A点坐标
        {
            Base_X = Mapping_PointA_X;
            Base_Y = Mapping_PointA_Y;
        }
        
        if(Base_Y >Mapping_NormalPoint1_Y)
        {
            State4_KL = (int16)(((int32)((int16)(Mapping_NormalPoint1_X + 1) - Base_X) * 100) / (Base_Y - (int16)Mapping_NormalPoint1_Y));
            E_SlopeValid = 1;                                       //计算出正确斜率，可以缓存
        }


        for (j = Mapping_PointA_Y; j > Mapping_NormalPoint1_Y; j --)
        {
            if(Mapping_NormalPoint1_Valid == 1 && E_SlopeValid == 1)
            {
                Lx_Plus =  (int16)((Mapping_NormalPoint1_X + 1) - (((int32)State4_KL * ((int32)j - (int32)Mapping_NormalPoint1_Y)) / 100));
                if(Lx_Plus < 1)  Lx_Plus = 1;
                if(Lx_Plus > IPM_W - 3) Lx_Plus = IPM_W - 3;
                IPM_L_Edge[j] = Lx_Plus;
                tft180_draw_point(IPM_L_Edge[j], j, RGB565_BLUE);
            }
            else
            {
                break;
            }
        }
    }
    

    return Out_Flag;
}

// /*=========只有B点的响应=========*/
// uint8 Cross_State_OnlyB_Action(uint16 B_X, uint16 B_Y)
// {
//     uint16 i;
//     uint16 j;
//     uint16 F_PointX = 0;
//     uint16 F_PointY = 0;
//     uint8  F_Found  = 0;
//     int16  Base_X = 0;          //补线锚点坐标
//     int16  Base_Y = 0;          //补线锚点坐标
//     int16  Rx_Plus = 0;
//     uint8  Out_Flag = 0;
//     int16  State5_KR     = 0;                     //右侧补线斜率
//     uint8  F_SlopeValid  = 0;                     //F侧斜率是否成功算出过

// 	if(Mapping_PointB_Valid == 0)
// 	{
// 		return 1;                               //映射无效时退出本次单侧补线
// 	}

//     //A点丢失：从B点所在列起逐列向左，每列向上找十字上边界，再上移Cross_Top_Gap行判定右边界点F
//     if(B_Y > 3 && B_Y < IPM_H && B_X > 0 && B_X < IPM_W)
//     {
//         // for(j = B_X; j > 2; j --)              
//         for(j = B_X; j > (Mid_Linex - 10); j --)   //必要：限制搜索宽度
//         {
//             F_PointY = 0;                       //每列重置，避免沿用上一列的行号
//             for(i = B_Y; i > 2; i --)
//             {
//                 if(IPM_Image[i][j] == WHITE && IPM_Image[i - 1][j] == BLACK && IPM_Image[i - 2][j] == BLACK)
//                 {
//                     F_PointY = i;
//                     break;
//                 }
//             }

//             if(F_PointY <= Cross_Top_Gap + 1)
//             {
//                 continue;
//             }

//             F_PointY = F_PointY - Cross_Top_Gap;    //统一成上移后的判定行，斜率/补线起点都用它

//             if(IPM_Image[F_PointY][j] == BLACK
//                  && IPM_Image[F_PointY][j - 1] == WHITE
//                  && IPM_Image[F_PointY][j - 2] == WHITE)
//             {
//                 F_PointX = j;
//                 F_Found = 1;
//                 break;
//             }
//         }
//     }

//     if(F_Found == 1)
//     {
//         if(IPM_R_Edge[Key_Row] > 0)                    //优先用底行真实右边界
//         {
//             Base_X = IPM_R_Edge[Key_Row];
//             Base_Y = Key_Row;
//         }
//         else if(B_X != 0 && B_Y != 0 && B_Y > F_PointY)   //基准行不存在，使用B点坐标
//         {
//             Base_X = B_X;
//             Base_Y = B_Y;
//         }

//         if(Base_Y > F_PointY)
//         {
//             State5_KR = (int16)(((int32)((int16)F_PointX - Base_X) * 100) / (Base_Y - (int16)F_PointY));
//             F_SlopeValid = 1;
//         }
//     }

//     for(i = F_PointY; i < IPM_H - 1; i ++)
//     {
//         if(F_Found == 1 && F_SlopeValid == 1)
//         {
//             Rx_Plus = (int16)((int32)F_PointX - (((int32)State5_KR * ((int32)i - (int32)F_PointY)) / 100));   //以F为锚点向下补线
//             if(Rx_Plus < 1)
//             {
//                 Rx_Plus = 1;
//             }
//             if(Rx_Plus > IPM_W - 3)
//             {
//                 Rx_Plus = IPM_W - 3;
//             }
//             Out_Flag = Check_A_or_B_ConfirmLoseOne(1,i);
//             if(Out_Flag == 1)
//             {
//                 return Out_Flag;
//             }
//             else
//             {
//                 IPM_R_Edge[i] = Rx_Plus;
//                 tft180_draw_point(IPM_R_Edge[i], i, RGB565_BLUE);
//             }
//         }
//         else
//         {
//             break;
//         }
//     }

//     return Out_Flag;
// }


// /*============AB点丢失的时候的响应===============*/
// void Cross_State_ABLost_Action()             
// {
//     uint8 i;
//     uint8 j; 
//     uint8 Mapping_NormalPoint1_X = 0;
//     uint8 Mapping_NormalPoint1_Y = 0;
//     uint8 F_PointX = 0;
//     uint8 F_PointY = 0;
//     uint8 E_Found = 0;
//     uint8 F_Found = 0;
//     int16 Lx_Plus = 0;
//     int16 Rx_Plus = 0;
//     uint8 E_CountBlack = 0;         //在一轮统计中，E点周围黑点个数
//     uint8 F_CountBlack = 0;         //在一轮统计中，F点周围黑点个数
//     uint8 Normal_EPoitn_Flag = 0;  //找到正常E点的标志位
//     uint8 Normal_FPoitn_Flag = 0;  //找到正常F点的标志位
//     uint8 Expansion_Step = 0;      //膨胀步数，限制最大膨胀次数


//     F_Found = 0;
//     E_Found = 0;
//     Normal_EPoitn_Flag = 0;
//     Normal_FPoitn_Flag = 0;

//     //E点从左边开始，向上找黑白跳变点，再由这一行向右找黑白跳变点
//     for(j = EdgeSkip; j < (IPM_W - 2); j ++)
//     {
//         Mapping_NormalPoint1_Y = 0;                       
//         for(i = LowEdge_Start; i > 2; i --)
//         {
//             if(IPM_Image[i][j] == WHITE && IPM_Image[i - 1][j] == BLACK && IPM_Image[i - 2][j] == BLACK)
//             {
//                 Mapping_NormalPoint1_Y = i;
//                 break;
//             }
//         }

//         if(Mapping_NormalPoint1_Y <= Cross_Top_Gap + 1)
//         {
//             continue;
//         }

//         Mapping_NormalPoint1_Y = Mapping_NormalPoint1_Y - Cross_Top_Gap;    //统一成上移后的判定行，斜率/补线起点都用它

//         if(IPM_Image[Mapping_NormalPoint1_Y][j] == BLACK
//             && IPM_Image[Mapping_NormalPoint1_Y][j + 1] == WHITE 
//             && IPM_Image[Mapping_NormalPoint1_Y][j + 2] == WHITE)
//         {
//             Mapping_NormalPoint1_X = j;
//             E_Found = 1;
//             break;
//         }
//     }

    
//     //F点：从画面右侧开始扫，与E点镜像

//     for(j = (IPM_W - EdgeSkip); j >2; j --)               //逐列向左，j>=3保证j-2不越界
//     {
//         F_PointY = 0;                                       //每列重置，避免沿用上一列的行号
//         for(i = LowEdge_Start; i > 2; i --)
//         {
//             if(IPM_Image[i][j] == WHITE && IPM_Image[i - 1][j] == BLACK && IPM_Image[i - 2][j] == BLACK)
//             {
//                 F_PointY = i;
//                 break;
//             }
//         }

//         if(F_PointY <= Cross_Top_Gap + 1)
//         {
//             continue;
//         }

//         F_PointY = F_PointY - Cross_Top_Gap;    //统一成上移后的判定行，斜率/补线起点都用它

//         if(IPM_Image[F_PointY][j] == BLACK
//             && IPM_Image[F_PointY][j - 1] == WHITE
//             && IPM_Image[F_PointY][j - 2] == WHITE)
//         {
//             F_PointX = j;
//             F_Found = 1;
//             break;
//         }
//     }

//     //初步判定之后，对E点进行合规性判断
//     if(E_Found == 1 && Mapping_NormalPoint1_X >= 3 && Mapping_NormalPoint1_X <= IPM_W - 4 && Mapping_NormalPoint1_Y + 2 < IPM_H
//         && IPM_Image[Mapping_NormalPoint1_Y + 2][Mapping_NormalPoint1_X] == WHITE
//         && IPM_Image[Mapping_NormalPoint1_Y][Mapping_NormalPoint1_X - 3] == BLACK
//         && IPM_Image[Mapping_NormalPoint1_Y][Mapping_NormalPoint1_X + 3] == WHITE)
//     {
//         Normal_EPoitn_Flag = 1;
//     }

//     //对F点进行合规性判断
//     if(F_Found == 1 && F_PointX >= 3 && F_PointX <= IPM_W - 4 && F_PointY + 2 < IPM_H
//         && IPM_Image[F_PointY + 2][F_PointX] == WHITE
//         && IPM_Image[F_PointY][F_PointX - 3] == WHITE
//         && IPM_Image[F_PointY][F_PointX + 3] == BLACK)
//     {
//         Normal_FPoitn_Flag = 1;
//     }

//     //双侧都合规且高差在范围内时，暂存锚点供后续帧兜底用
//     if(Normal_EPoitn_Flag == 1 && Normal_FPoitn_Flag == 1 && ((Mapping_NormalPoint1_Y >= F_PointY ? (Mapping_NormalPoint1_Y - F_PointY) : (F_PointY - Mapping_NormalPoint1_Y)) <= FindEF_Span))
//     {
//         Last_Mapping_NormalPoint1_X = Mapping_NormalPoint1_X;
//         Last_Mapping_NormalPoint1_Y = Mapping_NormalPoint1_Y;
//         Last_F_PointX = F_PointX;
//         Last_F_PointY = F_PointY;
//         E_LastValid = 1;
//         F_LastValid = 1;
//     }
    
//     //E点自身找到且合规才膨胀
//     if(Normal_EPoitn_Flag == 1)
//     {
//         Expansion_Step = 0;
//         while(Mapping_NormalPoint1_X < IPM_W - 2 && Expansion_Step < Max_Expansion_Step)      //限制右移范围
//         {
//             E_CountBlack = 0;                                   
//             for(i = 0; i < 5; i ++)
//             {
//                 if(IPM_Image[(int8)Mapping_NormalPoint1_Y + L_expansionY_Plus[i]][(int8)Mapping_NormalPoint1_X + L_expansionX_Plus[i]] == BLACK)
//                 {
//                     E_CountBlack ++;
//                 }
//             }
//             if(E_CountBlack >= Expansion_BlackBlock)            //采满5点后再判定
//             {

//                 Mapping_NormalPoint1_X = Mapping_NormalPoint1_X + 1;
//                 IPM_Image[Mapping_NormalPoint1_Y][Mapping_NormalPoint1_X] = BLACK;    //补黑点
//                 Expansion_Step ++;
//             }
//             else
//             {
//                 break;
//             }
//         }
//     }

//     //F点自身找到且合规才膨胀
//     if(Normal_FPoitn_Flag == 1)
//     {
//         Expansion_Step = 0;
//         while(F_PointX > 1 && Expansion_Step < Max_Expansion_Step)              //限制左移范围，防止膨胀过多
//         {
//             F_CountBlack = 0;                                   //每轮重新统计5个点
//             for(j = 0; j < 5; j ++)
//             {
//                 if(IPM_Image[(int8)F_PointY + R_expansiony_Plus[j]][(int8)F_PointX + R_expansionX_Plus[j]] == BLACK)
//                 {
//                     F_CountBlack ++;
//                 }
//             }
//             if(F_CountBlack >= Expansion_BlackBlock)            
//             {
//                 F_PointX = F_PointX - 1;
//                 IPM_Image[F_PointY][F_PointX] = BLACK;    //补黑点
//                 Expansion_Step ++;
//             }
//             else
//             {
//                 break;
//             }
//         }
//     }
   


//     for(i = Mapping_NormalPoint1_Y; i < IPM_H - 1; i ++)
//     {
//         if(E_Found == 1)
//         {
//             if(Normal_EPoitn_Flag == 1)
//             {
//                 // Lx_Plus = (int16)((int32)(Mapping_NormalPoint1_X) - (((int32)KL * ((int32)i - (int32)Mapping_NormalPoint1_Y)) / 100));           //以E为锚点向下延伸，KL本身含符号
//                 Lx_Plus = Mapping_NormalPoint1_X;
//             }
//             else if(Normal_EPoitn_Flag == 0)
//             {
//                 if(E_LastValid == 1)
//                 {
//                     // Lx_Plus = (int16)((int32)(Last_Mapping_NormalPoint1_X) - (((int32)KL * ((int32)i - (int32)Last_Mapping_NormalPoint1_Y)) / 100));           //以E为锚点向下延伸，KL本身含符号
//                     Lx_Plus = Last_Mapping_NormalPoint1_X;
//                 }
//                 else
//                 {
//                     break;
//                 }
//             }
//             if(Lx_Plus < 1) 
//             {
//             Lx_Plus = 1;
//             }  
//             if(Lx_Plus > IPM_W - 3)
//             {
//                 Lx_Plus = IPM_W - 3;
//             }  
//             IPM_L_Edge[i] = Lx_Plus;
//             tft180_draw_point(IPM_L_Edge[i], i, RGB565_BLUE);
//         }
//         else
//         {
//             break;
//         }
    	
//     }

//     for (j = F_PointY; j < IPM_H - 1; j ++)
//     {
//         if(F_Found == 1)
//         {
//             if(Normal_FPoitn_Flag == 1)
//             {
//                 Rx_Plus = F_PointX;
//             }
//             else if(Normal_FPoitn_Flag == 0)
//             {
//                 if(F_LastValid == 1)
//                 {
//                     Rx_Plus = Last_F_PointX;
//                 }
//                 else
//                 {
//                     break;
//                 }
//             }
//             if(Rx_Plus < 1)
//             {
//                 Rx_Plus = 1;
//             }   
//             if(Rx_Plus > IPM_W - 3) 
//             {
//             Rx_Plus = IPM_W - 3; 
//             } 
//             IPM_R_Edge[j] = Rx_Plus;
//             tft180_draw_point((IPM_R_Edge[j]), j,RGB565_BLUE);
//         }
//         else
//         {
//             break;
//         }
//     }

// }

// /*确认进入A/B单个丢失逻辑*/
// //输入参数1： 选择A点或者B点丢失， 1为A丢失， 2为B丢失
// //输入参数2： 当前点的Y轴位置
// uint8 Check_A_or_B_ConfirmLoseOne(uint8 Choose_AorB_Lose, int16 Point_LocationY)
// {
    
//     static int16 LastL_StopX = 0;             //A点丢失时，左侧Ledge的历史值
//     static int16 LastR_StopX = 0;             //B点丢失时，右测Redge的历史值
//     static int16 NowL_StopX = 0;              //A点丢失时，左侧Ledge的更新值
//     static int16 NowR_StopX = 0;              //B点丢失时，右侧Redge的更新值
//     static int16 Qualified_Num = 0;
//     uint8 Out_AorBlose_Flag = 0;


//     Out_AorBlose_Flag = 0;
    
//     //逻辑：补线的时候，检查左或者右边界点外扩趋势，假如外扩趋势大于2个像素/行，且连续3次，判定为弯道
    
//     if(Choose_AorB_Lose == 1)               // A点丢失
//     {
//         if(IPM_L_Edge[Point_LocationY] >= 0)
//         {
//             LastL_StopX = NowL_StopX;
//             NowL_StopX  = IPM_L_Edge[Point_LocationY];
//             if(LastL_StopX >= NowL_StopX && LastL_StopX - NowL_StopX >= 3)
//             {
//                 Qualified_Num ++;
//                 if(Qualified_Num >= CheckAorBLose_Confirm_Cols)
//                 {
//                     Qualified_Num = 0;
//                     Out_AorBlose_Flag = 1;
//                 }
//             }
//         }
//         else
//         {
//             Out_AorBlose_Flag = 0;
//         }

//     }


    
//     if(Choose_AorB_Lose == 2)              //B点丢失
//     {
//          if(IPM_R_Edge[Point_LocationY] >= 0)
//         {
//             LastR_StopX = NowR_StopX;
//             NowR_StopX  = IPM_R_Edge[Point_LocationY];
//             if(LastR_StopX <= NowR_StopX && NowR_StopX - LastR_StopX >= 3)
//             {
//                 Qualified_Num ++;
//                 if(Qualified_Num >= CheckAorBLose_Confirm_Cols)
//                 {
//                     Qualified_Num = 0;
//                     Out_AorBlose_Flag = 1;
//                 }
//             }
//         }
//         else
//         {
//             Out_AorBlose_Flag = 0;
//         }

//     }   


//     return Out_AorBlose_Flag;
// }


//  /*===========检查是否要返回普通状态===========*/
// uint8 Check_BackNormalState(void)             
// {
   
//     uint8 i;
//     uint8 Now_Line_Width; 
//     uint8 Break_Flag = 0;
//     uint8 Qualified_Num = 0;
//     uint8 L_startX = 0;
//     uint8 R_StopX = 0;


//     if(End_Line < 10)               
//     {
//         return 0;
//     }

//     for(i = 0; i < 10; i ++)
//     {
//         for(L_startX = Mid_Linex; L_startX > 2; L_startX -= 2) //找左边起始点
//         {
//             if(IPM_Image[End_Line - i][L_startX] == BLACK)
//             {
//                 break;
//             }
//             else if(L_startX < 2)
//             {
//                 L_startX = 2;
//                 break;
//             }
//         }

//         for(R_StopX = Mid_Linex; R_StopX < IPM_W - 3; R_StopX += 2) //找右边起始点
//         {
//             if(IPM_Image[End_Line - i][R_StopX] == BLACK)
//             {
//                 break;
//             }
//             else if(R_StopX > IPM_W - 3)
//             {
//                 R_StopX = IPM_W - 3;
//                 break;
//             }
//         }

//         if(R_StopX > L_startX)
//         {
//             Now_Line_Width = R_StopX - L_startX;
//             if(Now_Line_Width >= Min_Roadwidth && Now_Line_Width <= Max_RoadWidth)      //检测赛道长度是否在合理范围
//             {
//                 Qualified_Num ++;
//             }
//         }
        

//         if(Qualified_Num >= Qualified_Times)
//         {
//             Qualified_Num = 0;
//             Break_Flag = 1;
//             return Break_Flag;  
//         }

//     }

//     return Break_Flag;
// }

// /*=====检查单侧丢线角点是否具有真实十字的横向白色支路==========*/
// //参数：1.选择哪边丢失（1，A点丢失，检查B点    2.B点丢失，检查A点），以及存在点的坐标
// //返回：1为真十字单侧丢线，0为弯道伪角点或特征不足
// uint8 Check_A_or_B_RealLose(uint8 Lose_Side, uint16 PointX, uint16 PointY)
// {
//     int16 i;
//     int16 j;
//     uint8 Quali_Times;                //朝外连续白长度符合要求的行数
//     uint8 White_Length;               //当前行从角点朝外的连续白长度
//     uint8 Out_Flag;

//     Quali_Times = 0;
//     Out_Flag = 0;

//     if((Lose_Side != 1 && Lose_Side != 2) || PointX >= GRAY_W || PointY < 3 || PointY >= GRAY_H)
//     {
//         return 0;
//     }

//     for(i = 1; i < 4; i ++)
//     {
//         White_Length = 0;

//         if(Lose_Side == 1)               //A点丢失，从B点向左检查横向支路
//         {
//             for(j = (int16)PointX; j > 0; j --)
//             {
//                 if(Image1[j][(int16)PointY - i] == BLACK)
//                 {
//                     break;
//                 }
//                 White_Length ++;
//             }
//         }
//         else                             //B点丢失，从A点向右检查横向支路
//         {
//             for(j = (int16)PointX; j < GRAY_W; j ++)
//             {
//                 if(Image1[j][(int16)PointY - i] == BLACK)
//                 {
//                     break;
//                 }
//                 White_Length ++;
//             }
//         }

//         if(White_Length >= WhiteBlock_Num)
//         {
//             Quali_Times ++;
//         }
//     }

//     if(Quali_Times >= Real_AorB_LoseCon)
//     {
//         Out_Flag = 1;
//     }
//     return Out_Flag;
// }

