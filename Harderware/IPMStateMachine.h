#ifndef __IPMSTATEMACHINE_H
#define __IPMSTATEMACHINE_H

#define IPM_Cross_State_Normal   1        //无十字
#define IPM_Cross_State_ABExist  2        //A,B点存在
#define IPM_Cross_State_ABLost   3        //A,B点丢失，惯性补线
#define IPM_Cross_State_OnlyA    4        //只看到A点，B点丢失
#define IPM_Cross_State_OnlyB    5        //只看到B点，A点丢失


void IPM_Cross_Element_Handling(void);


/*================以下为内部函数============*/
uint8 IPM_Cross_State_ABExist_Action() ;
void IPM_Cross_State_Normal_Action();
uint8 IPM_Cross_State_OnlyA_Action();
uint8 IPM_Cross_State_OnlyB_Action();
uint8 IPM_Cross_State_ABLost_Action();    
#endif
