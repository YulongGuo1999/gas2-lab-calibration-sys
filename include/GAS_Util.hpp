#ifndef _GAS_UTIL_HPP_
#define _GAS_UTIL_HPP_

#define STR_BUF_MAX 1024*64
#define HY_UNVALID_VALUE -999999.0
#define SPEC_HALF_WIN_PER_TEST 5 //每次测试，测量的光谱波长大致宽度（一组单色激光波长落在几个像元的一半）
#define LN2 0.6931471805599453
#define SG_P 4
/**
#define B1_NOM_FWHM 0.04
#define B2_NOM_FWHM 0.13
#define B3_NOM_FWHM 0.13
#define B4_NOM_FWHM 0.13
**/
#define B1_NOM_FWHM 0.04
#define B2_NOM_FWHM 0.07
#define B3_NOM_FWHM 0.09
#define B4_NOM_FWHM 0.1

#include "assert.h"
#include <io.h>
#include <time.h>
#include <numeric>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <regex>

#include <gsl/gsl_vector.h>
#include <gsl/gsl_matrix.h>
#include <gsl/gsl_blas.h>
#include <gsl/gsl_multifit.h>
#pragma pack(1)
#define HALF_SLIT_WIN 3


/*
inline uint16_t Char2(int8_t* p2);
inline uint32_t Char4(int8_t* p2);
inline uint32_t Char4_1(int8_t* p2);
inline uint64_t Char6(int8_t* p2);
*/

/***
 * @brief convert 6 byte to uint64_t
 ***/
inline uint64_t Byte6(uint8_t* p6)
{
    uint64_t v;
    uint64_t v1;
    v = p6[0];
    v = v << 40;
    v1 = p6[1];
    v1 = v1 << 32;
    return v + v1 + (p6[2] << 24) + (p6[3] << 16) + (p6[4] << 8) + p6[5];
}
inline int16_t Char2(uint8_t* p2)
{
    int16_t v, v1, v2, s0;
    s0 = p2[0] & 0x80;
    if (s0 != 0x80)
        //positive
    {
        v1 = p2[0];
        v1 = (v1 << 8) + p2[1];
    }
    else
        //negative
    {
        s0 = s0 << 8; //sign bit;
        v1 = p2[0]; //no sign bit
        v1 = ((~v1) & 0x7F) << 8;
        v2 = p2[1];
        v2 = ((~v2) & 0xFF);

        v = v1 | v2;
        //complemet code
        v1 = v + 1;
        v1 = v1 | s0;
    }
    return v1;

}
inline int32_t Char4_1(uint8_t* p4)
{
    int32_t v;
    char* pv = (char*)&v;
    char* pv4 = (char*)&p4;
    memcpy(pv, pv4 + 3,1);
    memcpy(pv + 1, pv4 + 2, 1);
    memcpy(pv + 2, pv4 + 1, 1);
    memcpy(pv + 3, pv4, 1);
    return v;
}
inline int32_t Char4(uint8_t* p4)
{
    int32_t v;
    int32_t v1, v2, v3, v4, s0;
    s0 = p4[0] & 0x80; //sign bit

    if (s0 != 0x80)
        //positive,raw code = complement code ,but big endian must convert to little endian
    {
        //printf("positive\n");
        v1 = p4[0];
        v1 = (v1 << 8) | p4[1];
        v1 = (v1 << 8) | p4[2];
        v1 = (v1 << 8) | p4[3];
    }
    else
        //negative
    {

        s0 = s0 << 24; //sign bit;
        v1 = p4[0]; //no sign bit
        v1 = ((~v1) & 0x7F) << 24;
        v2 = p4[1];
        v2 = ((~v2) & 0xFF) << 16;
        v3 = p4[2];
        v3 = ((~v3) & 0xFF) << 8;
        v4 = p4[3];
        v4 = ((~v4) & 0xFF);
        //inverse code,no sign bit
        v = v1 | v2 | v3 | v4;
        //complemet code
        v1 = v + 1;
        v1 = v1 | s0;
    }
    return v1;
}
/***
 * @brief convert 6 byte to int64_t,with complement,raw data is big endian
 ***/
inline int64_t Char5(uint8_t* p5)
{
    int64_t v;
    int64_t v1, v2, v3, v4, v5,  s0;
    s0 = p5[0] & 0x80; //sign bit

    if (s0 != 0x80)
        //positive,raw code = complement code ,but big endian must convert to little endian
    {
        //printf("positive\n");
        v1 = p5[0];
        v1 = (v1 << 8) | p5[1];
        v1 = (v1 << 8) | p5[2];
        v1 = (v1 << 8) | p5[3];
        v1 = (v1 << 8) | p5[4];
    }
    else
        //negative
    {

        s0 = s0 << 56; //sign bit;
        v1 = p5[0]; //no sign bit
        v1 = ((~v1) & 0x7F) << 32;
        v2 = p5[1];
        v2 = ((~v2) & 0xFF) << 24;
        v3 = p5[2];
        v3 = ((~v3) & 0xFF) << 16;
        v4 = p5[3];
        v4 = ((~v4) & 0xFF) << 8;
        v5 = p5[4];
        v5 = ((~v5) & 0xFF);
        //inverse code,no sign bit
        v = v1 | v2 | v3 | v4 | v5 ;
        //complemet code
        v1 = v + 1;
        v1 = v1 | s0;
    }
    return v1;
}
/***
 * @brief convert 6 byte to int64_t,with complement,raw data is big endian
 ***/
inline int64_t Char6(uint8_t* p6)
{
    int64_t v;
    int64_t v1, v2, v3, v4, v5, v6, s0;
    s0 = p6[0] & 0x80; //sign bit

    if (s0 != 0x80)
        //positive,raw code = complement code ,but big endian must convert to little endian
    {
        //printf("positive\n");
        v1 = p6[0];
        v1 = (v1 << 8) | p6[1];
        v1 = (v1 << 8) | p6[2];
        v1 = (v1 << 8) | p6[3];
        v1 = (v1 << 8) | p6[4];
        v1 = (v1 << 8) | p6[5];
    }
    else
        //negative
    {

        s0 = s0 << 56; //sign bit;
        v1 = p6[0]; //no sign bit
        v1 = ((~v1) & 0x7F) << 40;
        v2 = p6[1];
        v2 = ((~v2) & 0xFF) << 32;
        v3 = p6[2];
        v3 = ((~v3) & 0xFF) << 24;
        v4 = p6[3];
        v4 = ((~v4) & 0xFF) << 16;
        v5 = p6[4];
        v5 = ((~v5) & 0xFF) << 8;
        v6 = p6[5];
        v6 = ((~v6) & 0xFF);
        //inverse code,no sign bit
        v = v1 | v2 | v3 | v4 | v5 | v6;
        //complemet code
        v1 = v + 1;
        v1 = v1 | s0;
    }
    return v1;
}
/**
 * @brief calc raw code from complement code
 */
inline int64_t Char5R(uint8_t* p5)
{
    int64_t v;
    int64_t v1, v2, v3, v4, v5,  s0;
    uint8_t* pv;
    s0 = p5[0] & 0x80; //sign bit

    if (s0 != 0x80)
        //positive,raw code = complement code ,but big endian must convert to little endian
    {
        //printf("positive\n");
        v1 = p5[0];
        v1 = (v1 << 8) | p5[1];
        v1 = (v1 << 8) | p5[2];
        v1 = (v1 << 8) | p5[3];
        v1 = (v1 << 8) | p5[4];
    }
    else
        //negative
    {
        
        v = p5[0]&0x7F;
        v = (v << 8) | p5[1];
        v = (v << 8) | p5[2];
        v = (v << 8) | p5[3];
        v = (v << 8) | p5[4];
        printf("v->%llx\n",v);
        v=v-1;
        pv=(uint8_t*)&v;
        printf("v->%llx\n",v);
        printf("pv->");
        for(int i=0;i<5;i++)
            printf("%x ",pv[i]);
        printf("\n");
        s0 = s0 << 32; //manti sign bit;
        v1 = pv[4]; //no sign bit
        v1 = ((~v1) & 0x7F) << 32;
        printf("v1->%llx\n",v1);
        v2 = pv[3];
        v2 = ((~v2) & 0xFF) << 24;
        printf("v2->%llx\n",v2);
        v3 = pv[2];
        v3 = ((~v3) & 0xFF) << 16;
        printf("v3->%llx\n",v3);
        v4 = pv[1];
        v4 = ((~v4) & 0xFF) << 8;
        printf("v4->%llx\n",v4);
        v5 = pv[0];
        printf("v5->%llx\n",v5);
        v5 = ((~v5) & 0xFF);
        printf("v5->%llx\n",v5);
        //inverse code,no sign bit
        v = v1 | v2 | v3 | v4 | v5 ;
        printf("v->%llx\n",v);
        //complemet code
        v1 = v | s0;
        printf("v1->%llx\n",v1);
    }
    return v1;
}
std::vector<std::string> s_split(const std::string& in, const std::string& delim) {
	std::regex re{ delim };
	return std::vector<std::string> {
		std::sregex_token_iterator(in.begin(), in.end(), re, -1),
		std::sregex_token_iterator()
	};
}
typedef union _MIL
{
    double _v;
    uint64_t _u;
}MIL;
/**
 * @brief 
 * @param p6 按照MIL1750协议存储的48bit浮点型，
 * p[0]:sign+MONTISSAMS[1-7]
 * p[1]:MONTISSAMS[8-15]
 * p[2]:MONTISSAMS[16-23]
 * p[3]:EXPONENT[24-31]
 * p[4]:MANTISSALS[32-39]
 * p[5]:MANTISSALS[40-47]
 */
double MIL1750(uint8_t* p6)
{

    MIL mil;
    uint64_t manti;
    uint64_t s0;
    uint64_t u64;
    ///mantimas
    uint8_t p40[5];
    ///exponent`
    uint8_t expo;
    int ii;
    mil._u=p6[3];
    memcpy(p40,p6,3);
    memcpy(p40+3,p6+4,2);
    ///calc mantissams of MIL1750 ,low 40 bit is valid,calc raw by complement ,so "R" is needed
    manti=Char5R(p40);
    ///sign flag
    s0=p6[3]&0x80;
    ///calc MIL1750's complement of exponent,v's mem is high 12 bit of IEEE double
    if(s0!=0x80)
    {
        expo=p6[3];
    }
    else
    {
        expo=(p6[3]&0x7F);
        ///inverse process ,from compolement to raw code
        expo=expo-1;
        expo=(~expo)&0x7F;
        expo=expo|(p6[3]&0x80);
    }
    //mov to 0 bit;
    s0=s0<<56;
    
    mil._u=s0;
    ///MIL manti 包含符号，IEEE不包含符号
    ///MTL manti 为40位，需要补足52位，左移12位
    u64=(manti<<12)&0x7FFFFFFFFFFFF;
    ///convert MIL mantissam ((-1)^sign*(2^-1)^mantissam*2^exponent)to IEEE mantissam(-1)^sign*(1+\sum{2^-i*b_i}*2^(e-1023),
    for(int i=0;i<40;i++)
    {
        s0=u64&0x8000000000000;
        if(s0==0x8000000000000)
        //0bit is 1
        {
            u64=(u64<<1)&0xFFFFFFFFFFFFF;
            ii=i;
            break;
        }
        else
        {
            u64=u64<<1;
        }
    }
    mil._u=mil._u|(u64&0xFFFFFFFFFFFFF);
    s0=p6[3]&0x80;
    if(s0!=0x80)
        u64=((expo&0x7F)+1023-ii)&0x7FF;
    else
        u64=(-(expo&0x7F)+1023-ii)&0x7FF;

    u64=u64<<52;
    mil._u=mil._u|u64;
    
    return mil._v;
   
}

typedef struct _FPAXY
{
    int32_t _x;         //along channels
    int32_t _y;         //along samples
    float _v;           //mean value
    _FPAXY()
    {
        _x = -1;
        _y = -1;
        _v = 0.0;
    }
}FPAXY;

typedef struct _HYTM
{
    struct tm _TM;
    int16_t _acdays; ///accumulate J2000 days,for GPS BC and J2000
    int _msscale;
    double _fracsec;    ///integer seconds record to _TM.tm_sec,fraction seconds is recorded;
    double _ms; ///raw ms or 0.1ms in GPS\BC\J2000time
}HYTM;

/**
 * @param msscale for millseconds scale ,GPS timecode is 1000 BC and J2000 is 10000
 */
inline HYTM TM6Char(uint8_t* p6,int msscale=10000)
{
    HYTM ht;
    int16_t acdays=Char2(p6);
    int32_t ms=Char4(p6+2);
    ht._acdays=acdays;
    ht._msscale=msscale;
    ht._ms=ms;
    ht._fracsec=ht._ms/msscale-(int)(ms/msscale);
    struct tm J2000;    //coordinate origin of time: 2000-01-01 12:00:00
    J2000.tm_year=2000-1900;
    J2000.tm_mon=0; ///
    J2000.tm_mday=1;
    J2000.tm_hour=12;
    J2000.tm_min=0;
    J2000.tm_sec=0;
    //J2000 second,Because mktime uses the local time zone, it should be paired with localtime
    time_t tmJ2000=mktime(&J2000);
    //Obs second
    time_t tmObs = tmJ2000 + acdays * 86400+(int)(ms / msscale);
    //use localtime to paired with mktime
    ht._TM=*(localtime(&tmObs));
    return ht;
} 

class FPAXYSortCriter
{
public:
    bool operator()(const FPAXY& a,const FPAXY& b) const
    {
        if(a._x<b._x)
            return true;
        else
            return false;
    }

};
enum MODE_SAMPLES
{
    MERGE_MODE_SAMPLES=38,
    RAW_MODE_SAMPLES=456,
    RAW_MODE_SAMPLES_B1=456,
    RAW_MODE_SAMPLES_B2=456,
    RAW_MODE_SAMPLES_B3=456,
    RAW_MODE_SAMPLES_B4=456,

};
enum MERGE_MODE
{
    MERGE=0x00,
    RAW=0x11
};
enum BAND_NAME
{
    B1=0x11,
    B2=0x22,
    B3=0x33,
    B4=0x44
};
enum CHANELS_SZ
{
    B1_CHANNEL_SIZE=1242,
    B2_CHANNEL_SIZE=1304,
    B3_CHANNEL_SIZE=1360,
    B4_CHANNEL_SIZE=1560
};
typedef struct _COOLER_CONTROL_PARAM
{
    uint8_t _q;//_quantity;
    uint8_t _current;
    uint8_t _maxq;
    uint8_t _P;
    uint8_t _I;
    uint8_t _D;

}COOLER_CONTROL_PARAM;
typedef struct _ENG_PARAM_RAW
{
    uint8_t BC_local_tm[6];
    uint8_t GPS_local_tm[6];
    uint8_t J2000_tm[6];
    uint8_t ATT_ms_cnt[4];
    uint8_t phi[4];
    uint8_t theta[4];
    uint8_t psi[4];
    uint8_t POS_ms_cnt[4];
    uint8_t X_deci[4];
    uint8_t Y_deci[4];
    uint8_t Z_deci[4];
    uint8_t X_cent_psec[4];
    uint8_t Y_cent_psec[4];
    uint8_t Z_cent_psec[4];
    uint8_t A_CODE1[12];
    /// 74 Byte End
    uint8_t Logi_Check_code[2];
    uint8_t J2000_days_2[2];
    uint8_t J2000_ms_2[4];
    uint8_t um_inner_ms[2];
    uint8_t X_ord[4];
    uint8_t Y_ord[4];
    uint8_t Z_ord[4];
    uint8_t VX_ord[4];
    uint8_t VY_ord[4];
    uint8_t VZ_ord[4];
    uint8_t ORB_a0_1[4];
    uint8_t ORB_e0_1[4];
    uint8_t ORB_i0_1[4];
    uint8_t ORB_Omega0_1[4]; //升交点赤经
    uint8_t ORB_omega0_1[4]; //近地点角距
    uint8_t ORB_M0_1[4];
    uint8_t POS_Flag[1];
    uint8_t STAR_available;
    uint8_t TM_Pulse[4];
    uint8_t Sum_CheckCode_1[2];
    uint8_t Err_Flag[2];
    uint8_t J2000_days_3[2];
    ///144 Byte End
    uint8_t J2000_ms_3[4];
    uint8_t ORB_a0_2[6];
    uint8_t ORB_e0_2[6];
    uint8_t ORB_i0_2[6];
    uint8_t ORB_Omega0_2[6]; //升交点赤经
    uint8_t ORB_omega0_2[6]; //近地点角距
    uint8_t ORB_f[6];
    uint8_t ORB_nt[6];
    uint8_t SOLAR_Drv_theta[6];
    uint8_t POW_info;
    uint8_t Sum_CheckCode_2;
    uint8_t SOLAR_Xo[2];
    uint8_t SOLAR_Yo[2];
    uint8_t SOLAR_Zo[2];
    //204Byte end
    uint8_t SOLAR_Calib_Inplace_1[2];
    uint8_t COOL_5VPower[2];
    uint8_t SOLAR_Calib_Inplace_2[2];
    uint8_t COOL_12VPower_1[2];
    uint8_t OPT_PrimBaffle_1[2];
    uint8_t COOL_12VPower_2[2];
    uint8_t CALI_lamp1_switch[2];
    uint8_t DATTRAN_Power[2];
    uint8_t CALI_lamp2_switch[2];
    uint8_t CALI_Det3_Temp_1[2]; ///?
    uint8_t CALI_lamp3_switch[2];
    uint8_t CALI_Det3_Temp_2[2]; ///?
    uint8_t CALI_15VPower[2];
    ///230Byte end
    uint8_t Reserve1[2];
    uint8_t OPT_PrimBaffle_2[2];
    uint8_t TEMC_5V[2];
    ///文档中是14 ，有误
    //uint8_t CALI_Det1_Sig[14];
    uint8_t CALI_Det1_Sig[2];
    uint8_t MOTO_2D_AZ_Off[2];
    uint8_t CALI_Det2_Sig[2];
    uint8_t MOTO_2D_AZ_On[2];
    uint8_t CALI_Det3_Sig[2];
    uint8_t MOTO_2D_AL_Off[2];
    uint8_t CALI_Det4_Sig[2];
    uint8_t MOTO_2D_AL_On[2];
    uint8_t SOLAR_CalibBuffle_MotAI[2];
    uint8_t MOTO_2D_24V_Pow[2];
    uint8_t SOLAR_CalibBuffle_MotBI[2];
    uint8_t MOTO_2D_5V_Pow[2];
    uint8_t OPT_PrimBuffle_MotAI[2];
    uint8_t Reserve2[2];
    uint8_t OPT_PrimBuffle_MotBI[2];
    uint8_t Reserve3[2];
    uint8_t RCOOL_Shell[2];
    uint8_t RCOOL_EarScreen[2];
    uint8_t Reserve4[4];
    uint8_t RCOOL_RBoard1[2];
    uint8_t RCOOL_Level1[2];
    uint8_t RCOOL_RBoard2[2];
    uint8_t COOLER_ECBox_WorkState[2];
    uint8_t COOLER_Temp_Accu[6];
    ///290 Byte end;
    COOLER_CONTROL_PARAM COOLER_1_CP;
    COOLER_CONTROL_PARAM COOLER_2_CP;
    uint8_t COOLER_Temp_Control_PT[2];
    uint8_t COOLER_Exec_cnt;
    uint8_t COOLER_FrmHead_Errnum;
    uint8_t AZ_Current_A;
    uint8_t AZ_Current_B;
    uint8_t AL_Current_A;
    uint8_t AL_Current_B;
    uint8_t AL_Pos[2];
    uint8_t AZ_Pos[2];
    uint8_t MOT_WorkMode;
    uint8_t MOT_WorkState;
    uint8_t CMD_Suc_cnt;
    uint8_t CMD_Err_Cnt;
    uint8_t CHECK_Suc_cnt;
    uint8_t CHECK_Err_cnt;
    uint8_t FRM_Header_Err_cnt_1;
    uint8_t POS_pack_cnt;
    uint8_t AL_Pos_pack[48];
    uint8_t AZ_Pos_pack[48];
    uint8_t AL_Ndir_Pos[2];
    uint8_t AZ_Ndir_Pos[2];
    uint8_t AL_LampCali_Pos[2];
    uint8_t AZ_LampCali_Pos[2];
    uint8_t AL_SolarCali_Pos[2];
    uint8_t AZ_SolarCali_Pos[2];
    /// 430 Byte end;
    uint8_t PID_Param_pack[56];
    uint8_t Reserve5[14];
    uint8_t CMD_Exec_Line_cnt;
    uint8_t INST_State_param;
    uint8_t MAINBODY_HeaterState[5];
    uint8_t INST_Temp_Ctrl_param[6];
    uint8_t FRM_Header_Err_cnt_2;
    uint8_t RCOOLER_Cover_State;
    ///辐冷一级温度 主(前12bit)备(后12bit)
    uint8_t RCOOLER_L1_Temp[3];
    uint8_t Reserve6[3];
    ///辐冷2 温度(后12bit)，前12bit备用
    uint8_t RCOOLER_2_Temp[3];
    uint8_t Reserve7[3];
    ///低温热管蒸发端(前12bit),冷凝端(后12bit)
    uint8_t HEATCUBE_1_Temp[3];
    uint8_t HEATCUBE_2_Temp[3];
    ///低温热管冷凝端(前12bit),蒸发端(后12bit)
    uint8_t HEATCUBE_3_Temp[3];
    uint8_t HEATCUBE_4_Temp[3];
    ///B3制冷机散热面(前12bit),外壳热管温度(后12bit)
    uint8_t B3_COOLER_Temp[3];
    ///B2探测器外壳(前12bit),TEC(后12bit)
    uint8_t B2_Detector_Temp[3];
    ///B2光学透反镜镜室(前12bit),棱镜1镜(后12bit)
    uint8_t B2_Mirror_1_Temp[3];
    ///B2棱镜4镜室温度,会聚镜室温度2
    uint8_t B2_Mirror_2_Temp[3];
    ///B2光学遮光罩温度1、2
    uint8_t B2_Opt_Shade_Temp[3];
    ///B2光学底板温度
    uint8_t B2_Opt_floor_Temp[3];
    ///上盖板散热面温度1、2
    uint8_t TOPCOV_Heat_Release_Temp[3];
    ///B1信息获取温度、信息获取电源温度
    uint8_t B1_INFO_ACQ_Temp[3];
    ///B2\B3信息获取温度
    uint8_t B2B3_INFO_ACQ_Temp[3];
    uint8_t B3B4_INFO_ACQ_Temp[3];
    ///温控箱壳体、电路板温度
    uint8_t TEMPCTRBOX_Temp[3];
    ///二维机构控制器、电源温度
    uint8_t D2MECHANISM_Temp[3];
    ///定标器控制温度、主光学挡板温度2
    uint8_t CALIB_MAINOPTSHUF_Temp[3];
    ///主光学挡板电机温度和方位电机温度2
    uint8_t MOT_MainOpt_AZ_Temp[3];
    ///俯仰左轴温度、右轴温度
    uint8_t AL_Left_Right_Axis_Temp[3];
    ///584 Byte End
    ///指向机构U型架右温度、左温度
    uint8_t PM_UFrame_Temp[3];
    ///遮光罩、积分球壳体温度
    uint8_t SHADE_ISS_Temp[3];
    ///定标挡板电机温度2、定标器温度
    uint8_t CALI_Inst_Cover_Temp[3];
    ///冷光学B3棱镜镜室测温1、2、3、4
    uint8_t B3_Prism_Room_Temp_1[3];
    uint8_t B3_Prism_Room_Temp_2[3];
    ///冷光学B3透镜组测温1、2、3、4
    uint8_t B3_Lens_Temp_1[3];
    uint8_t B3_Lens_Temp_2[3];
    ///冷光学B4棱镜镜室测温1、2、3、4
    uint8_t B4_Prism_Room_Temp_1[3];
    uint8_t B4_Prism_Room_Temp_2[3];
    ///冷光学B4透镜组测温1、2、3、4
    uint8_t B4_Lens_Temp_1[3];
    uint8_t B4_Lens_Temp_2[3];
    ///617 Byte End
    ///B3制冷机冷指、B4制冷机压缩机温度
    uint8_t B3B4_COOLER_Temp_1[3];
    ///B4制冷机气库温度、B3制冷剂热管冷凝端温度
    uint8_t B3B4_COOLER_Temp_2[3];
    ///B4制冷机热管蒸发端、狭缝前光学温度
    uint8_t B4COOLER_Slit_Temp[3];
    ///狭缝后光学温度、狭缝温度
    uint8_t SLIT_Temp[3];
    ///B1光学反射镜镜室温度、棱镜1镜室温度
    uint8_t B1_Mirror_Room_Temp_1[3];
    ///B1棱镜5镜室温度、汇聚镜室温度2
    uint8_t B1_Mirror_Room_Temp_2[3];

    ///B1光学遮光罩温度1、2
    uint8_t B1_Opt_Shade_Temp[3];
    ///B3/B4光学透反镜镜室温度、B3棱镜1镜室温度
    uint8_t B3B4_Mirror_Room_Temp[3];
    ///B3棱镜3镜室温度、B3光学遮光罩温度1
    uint8_t B3_MirrRoom_Shade_Temp[3];
    ///B3光学遮光罩温度2、B4棱镜1镜室温度
    uint8_t B3B4_Prism_Shade_Temp[3];
    ///B4棱镜3镜室温度、B4光学遮光罩温度1
    uint8_t B4_MirrRoom_Shade_Temp[3];
    ///650 Byte End
    ///B4光学遮光罩温度2、基准底板温度1
    uint8_t B4_Shade_Ref_Flr_Temp[3];
    ///基准底板温度2、B1光学底板温度1
    uint8_t REF_Flr_B1_Opt_Flr_Temp[3];
    ///B1光学底板温度2、B3/B4光学底板温度1、B3/B4光学底板温度2、B1探测器外壳温度
    uint8_t B1B3B4_Temp[6];
    ///B1TEC 冷链测温，电子学热管2温度
    uint8_t B1TEC_ELEC_HeatCube2_Temp[3];
    ///头部B1探测器散热面温度、B3杜瓦外壳测温
    uint8_t B1B3_Temp[3];
    ///B4杜瓦外壳测温、B1/B4信息箱热管温度
    uint8_t B1B4_Temp[3];
    ///B2/B3信息箱热管温度、电子学外贴热管温度
    uint8_t B2B3_ELEC_Temp[3];
    ///头部温控箱热管温度、头部电子学散热面中心温度
    uint8_t HEADER_Temp[3];
    ///制冷机前放盒测温
    uint8_t COOLER_APBox_Temp[2];
    //679 Byte End;
    uint8_t DATATRAN_Work_State;
    uint8_t B1_InfoAcqu_Work_State[2];
    uint8_t B1_InfoAcqu_422[2];
    uint8_t B1_Det_Temp[2];
    uint8_t B2_InfoAcqu_Work_State[2];
    uint8_t B2_InfoAcqu_422[2];
    uint8_t B2_Det_Temp[2];
    uint8_t B3_InfoAcqu_Work_State[2];
    uint8_t B3_InfoAcqu_422[2];
    uint8_t B3_Det_Temp[2];
    uint8_t B4_InfoAcqu_Work_State[2];
    uint8_t B4_InfoAcqu_422[2];
    uint8_t B4_Det_Temp[2];
    ///704Byte End;
    uint8_t DATATRAN_cnt[5];
    uint8_t SYS_Work_State;
    uint8_t QUE_remain_cmd_cnt;
    uint8_t SYS_CTR_State;
    uint8_t WORKMOD_cur;
    uint8_t WORKMOD_obj;
    uint8_t COOLER_ret_422[3];
    uint8_t TEMPCTR_ret_422[3];
    uint8_t D2_ret_422[3];
    uint8_t DATATRAN_ret_422[3];
    uint8_t MAINPADDLE_cnt;
    uint8_t AUTOCALIB_Orb_cnt;
    uint8_t ALLORBIT_cnt;
    uint8_t FLARE_MOT_Ctr_State;
    uint8_t SEALAND_State; //默认0为陆地
    uint8_t AL_OBJMode[2];
    uint8_t AZ_OBJMode[2];
    uint8_t PADDLE_53_440;
    uint8_t ERR_cnt[3];
    uint8_t Reserve8[11];
    ///750 Byte End
}ENG_PARAM_RAW;
typedef struct _ENG_PARAM
{
    HYTM BC_local_tm;
    HYTM GPS_local_tm;
    //double J2000_days_1;
    //double J2000_ms_1;
    HYTM J2000_tm;
    int32_t ATT_ms_cnt;

    inline void parse(ENG_PARAM_RAW& epr)
    {
        BC_local_tm=TM6Char(epr.BC_local_tm);
        GPS_local_tm=TM6Char(epr.GPS_local_tm);
        J2000_tm=TM6Char(epr.GPS_local_tm);
        ATT_ms_cnt=Char4(epr.ATT_ms_cnt);
    }
    

}ENG_PARAM;
typedef struct _GAS_PACK_HEADER_RAW
{
    uint64_t _frame_syn_code; //0xB4B45A5AAAAA8C8C
    uint8_t _frame_cnt[3];
    uint8_t _pack_len[3];
    uint8_t _band_num;
    uint8_t _pix_mode; //00H:合并 11H:全像素
    ENG_PARAM_RAW _eng_param;
}GAS_PACK_HEADER_RAW;
typedef struct _FRAME_HEADER_RAW
{
    uint8_t _lineflag[8];
    uint8_t _linecnt[4];
}FRAME_HEADER_RAW;
typedef struct _SIMP_HEADER
{
    uint8_t _head[34];
}SIMP_HEADER;

struct MAPINFO
{
    std::string _proj="UTM";

};
template <typename T>
struct PROJPARA 
{
    std::string _p;
    T _v;
};
typedef PROJPARA<float> FLTPROJPARA;




std::vector<double> gsl_polynomial_fit(std::vector<double> data_x,
                                       std::vector<double> data_y,
                                       const int order,
                                       double & chisq) 
{
  int n=data_x.size();  
  gsl_vector *y, *c;
  gsl_matrix *X, *cov;
  y = gsl_vector_alloc (n);
  c = gsl_vector_alloc (order+1);
  X   = gsl_matrix_alloc (n, order+1);
  cov = gsl_matrix_alloc (order+1, order+1);

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < order+1; j++) {  
      gsl_matrix_set (X, i, j, pow(data_x[i],j));
    }
    gsl_vector_set (y, i, data_y[i]);
  }

  gsl_multifit_linear_workspace * work = gsl_multifit_linear_alloc (n, order+1);
  gsl_multifit_linear (X, y, c, cov, &chisq, work);
  gsl_multifit_linear_free (work);

  std::vector<double> vc;
  for (int i = 0; i < order+1; i++) {
    vc.push_back(gsl_vector_get(c,i));
  }

  gsl_vector_free (y);
  gsl_vector_free (c);
  gsl_matrix_free (X);
  gsl_matrix_free (cov);

  return vc;
}

struct ENVIMETA
{
    std::string _desc="ENVI Image header";
    long   _samples;
    long   _lines;
    long   _bands;
    long   _datatype;
    std::string   _filetype="ENVI standard";
    std::string   _interleave="bsq";
    std::string   _wavlenunit="Unknown";
    std::string   _sensortype="Unknown";
    long   _headoff=0;
    long _argmax=-1;
    std::string _mapinfo="";
    std::vector<std::string> _bandnames;
    std::vector<float> _wavelength;
    std::vector<float> _fwhm;
    std::string projstr(std::vector<FLTPROJPARA> vp)
    {
        char tmpbuf[64];
        std::string projfmt="{PROJCS[\"%s\",GEOGCS[\"%s\",DATUM[\"%s\",SPHEROID[\"%s\",%f,%f]],PRIMEM[\"%s\",%f],UNIT[\"%s\",%f]],PROJECTION[\"%s\"]";
        if(!vp.empty())
        {
            for (int i=0;i<vp.size();i++)
            {
                sprintf(tmpbuf,",PARAMETER[\"%s\",%f]",vp[i]._p.c_str(),vp[i]._v);
                projfmt+=tmpbuf;
            }
        }
        projfmt+=",UNIT[\"%s\",%f]]";
        projfmt+="}\n";
    }
    void load(std::string fn)
    {
		FILE* fp;
		char buf[1024];
		//long i, j, k, cnt;
		//std::string fn1 = utf8_to_gb2312(fn);
        
        
        if((fn.rfind(".hdr")!=-1)
                ||fn.rfind(".HDR")!=-1)
        {
            fp = fopen(fn.c_str(), "r");
        }
        else
        {
            std::string ftmp;
            int pos;
            if((pos=fn.rfind("."))!=-1)
                ftmp=fn.substr(0,pos)+".hdr";
            fp = fopen(ftmp.c_str(), "r");
        }
		if (NULL == fp)
		{
			return;
		}
		while (NULL != fgets(buf, 1024, fp))
		{
			if (strstr(buf, "samples =") != NULL)
			{
				sscanf(buf, "samples = %d", &(_samples));
			}
			if (strstr(buf, "lines   =") != NULL)
			{
				sscanf(buf, "lines   = %d", &(_lines));
			}
			if (strstr(buf, "bands   =") != NULL)
			{
				sscanf(buf, "bands   = %d", &(_bands));
			}
			if (strstr(buf, "data type =") != NULL)
			{
				sscanf(buf, "data type =%d", &(_datatype));
			}
			if (strstr(buf, "interleave =") != NULL)
			{
				char b1[8];
				sscanf(buf, "interleave =%s", &b1);
                _interleave=_strlwr(b1);
			}
          	if (strstr(buf, "argmax =") != NULL)
			{
				sscanf(buf, "argmax = %d", &(_argmax));
			}
		
            if (strstr(buf, "sensor type =") != NULL)
            {
                char b1[512];
                sscanf(buf, "sensor type = %s", b1);
                _sensortype=b1;
            }
			if (strstr(buf, "wavelength = ") != NULL)
			{
				char* ptr = strstr(buf, "{");
				char* tokens=NULL;
				if (NULL != ptr)
				{
					if(strstr(ptr,",")!=NULL)
					{
						tokens = strtok(ptr, ",");
						if (tokens != NULL)
						{
                            _wavelength.push_back(atof(tokens));
	
							while (NULL != (tokens = strtok(NULL, ",")))
							{
								if (tokens[0] != 0x0D && tokens[1] != 0x0A)
								{
                                    _wavelength.push_back(atof(tokens));
								}
							}
						}
					}
					else
					{
						while (NULL != fgets(buf, 1024, fp))
						{
							ptr=buf;
							tokens = strtok(ptr, ",");
							if (tokens != NULL &&tokens[0] != 0x0D && tokens[0] != 0x0A)
							{
                                _wavelength.push_back(atof(tokens));
							}
							else
							{
								continue;
							}
							while (NULL != (tokens = strtok(NULL, ",")))
							{
								if (tokens[0] != 0x0D && tokens[1] != 0x0A)
								{
                                    _wavelength.push_back(atof(tokens));
								}
							}
							if (strstr(buf, "}") != NULL)
							{
								break;
							}

						}
					}

				}
				if (strstr(buf, "fwhm = ") != NULL)
				{
					char* ptr = strstr(buf, "{");
					char* tokens;
					if (NULL != ptr)
					{
						tokens = strtok(ptr, ",");
						if (tokens != NULL)
						{

                            _fwhm.push_back(atof(tokens));

							while (NULL != (tokens = strtok(NULL, ",")))
							{
								if (tokens[0] != 0x0D && tokens[1] != 0x0A)
								{
                                    _fwhm.push_back(atof(tokens));
								}
							}
						}
						else
						{
							while (NULL != fgets(buf, 1024, fp))
							{
								tokens = strtok(ptr, ",");
								if (tokens != NULL &&tokens[0] != 0x0D && tokens[0] != 0x0A)
								{
                                    _fwhm.push_back(atof(tokens));
								}
								else
								{
									continue;
								}
								while (NULL != (tokens = strtok(NULL, ",")))
								{
									if (tokens[0] != 0x0D && tokens[1] != 0x0A)
									{
                                        _fwhm.push_back(atof(tokens));
									}
								}
								if (strstr(buf, "}") != NULL)
								{
									break;
								}

							}
						}

					}
				}
			}
		}
		fclose(fp);

    }
    void output(std::string fn)
    {
        
		//QString s1 = QString(fn.c_str());
		//char b1[1024];
		//toLocalCar(s1, b1);
        //std::string b1=toMB(fn.c_str());
        std::string b1=fn;
		FILE* fp = fopen(b1.c_str(), "w");
		fprintf(fp, "ENVI\n");
		fprintf(fp, "description = {\n\t %s}\n",_desc.c_str());
        fprintf(fp, "%-8s= %d\n","samples",_samples);
        fprintf(fp, "%-8s= %d\n","lines",_lines);
        fprintf(fp, "%-8s= %d\n","bands",_bands);
		fprintf(fp, "header offset = %d\n",_headoff);
		fprintf(fp, "argmax = %d\n",_argmax);
		fprintf(fp, "file type = %s\n",_filetype.c_str());
		//1:Byte 2 : signed short 3 : signed long 4 : float 5 : double
		//6:2x32 comp 9: 2x64 comp 12: ushort 13:ulong 14 signed longlong 15 ulonglong
		
        ///mapinfo
        if(_mapinfo.compare("")!=0)
        {
            
        }
        fprintf(fp, "interleave = %s\n",_strlwr((char*)(_interleave.c_str())));
        fprintf(fp, "data type = %d\n",_datatype);
		fprintf(fp, "sensor type = %s\n",_sensortype.c_str());
		fprintf(fp, "byte order  = %d\n",0);
        if (!_wavelength.empty())
	    {
		    fprintf(fp, "wavelength units = %s\n",_wavlenunit.c_str());
	        fprintf(fp, "band names = {\n");
	        int grpcnt=6;
	        std::string wlbuf="";
	        std::string wlnbuf="";
	        int len=_wavelength.size();
	        char sbuf[32];
	        char snbuf[32];
	        for(int i=0;i<len;i+=grpcnt)
	        {
	            for(int j=0;j<grpcnt;j++)
	            {
	                if(i+j==len-1)
	                {
	                    sprintf(sbuf,"%-08.6f}\n",_wavelength[i]);
	                    wlbuf+=sbuf;
	                    sprintf(snbuf,"%s}\n",_bandnames[i].c_str());
	                    wlnbuf+=snbuf;
	                    break;
	                }
	                else
	                {
	                    if(j!=grpcnt-1)
			            {
			                sprintf(sbuf,"%-08.6f,",float(i));
			                wlbuf+=sbuf;
	                        sprintf(snbuf,"%s,",_bandnames[i].c_str());
	                        wlnbuf+=snbuf;
			            }
			
			            else
			            {
			                sprintf(sbuf,"%-08.6f,\n",float(i));
			                wlbuf+=sbuf;
	                        sprintf(snbuf,"%s,\n",_bandnames[i].c_str());
	                        wlnbuf+=snbuf;
			            }
	                }
	            }
	        }
	        fprintf(fp,wlnbuf.c_str());
	        fprintf(fp, "wavelength = {\n");
	        fprintf(fp,wlbuf.c_str());
        }
        


		fclose(fp);
    }

};


typedef struct _OBSDATA{

  double * t;
  double * y;
  size_t n;
}OBSDATA;
typedef struct _STATS {

    double _mean;
    double _max;
    double _min;
    double _sig;
}STATS;
typedef std::pair<std::string,int> HY_PAIR;

//map sort by value used
struct SortMapByValue
{
    bool operator()(const HY_PAIR& lhs,const HY_PAIR& rhs) const
    {
        return lhs.second<rhs.second;
    }
};
template<typename ForwardIterator, typename T>
void strided_iota(ForwardIterator first, ForwardIterator last, T value, T stride)
{
    while(first != last) {
        *first++ = value;
        value += stride;
    }
}
//根据key:samp_#detector_#chanell 对map<string,int> insert 进行按 channel 排序
class SortMapByChannel
{
public:
    bool operator()(const std::string& k1,const std::string& k2) const
    {
        int k1det,k1ch;
        int k2det,k2ch;
        sscanf(k1.c_str(),"samp_%d_%d",&k1det,&k1ch);
        sscanf(k2.c_str(),"samp_%d_%d",&k2det,&k2ch);
        return k1ch>k2ch;
    }
};
static auto cutNext(std::string stream, const std::string &str) {
    int nPos = stream.find(str);
    if (nPos != -1) {
        stream = stream.substr(nPos + str.size(), stream.size());
    }
    return stream;
}
 
static auto cutPre(std::string stream, const std::string &str) {
    int nPos = stream.find(str);
    if (nPos != -1) {
        stream = stream.substr(0, nPos);
    }
    return stream;
}
 
void TraverseDirectory(std::string path, std::vector<std::string>& files, std::string format)
{
	intptr_t  hFile = 0;
	struct _finddata_t fileinfo;
	std::string p;
	
    if ((hFile = _findfirst(p.assign(path).append("/*").c_str(), &fileinfo)) != -1) 
	{
		do
		{
			if ((fileinfo.attrib & _A_SUBDIR))//判断是否为文件夹
			{
				if (strcmp(fileinfo.name, ".") != 0 && strcmp(fileinfo.name, "..") != 0)//文件夹名中不含"."和".."
				{				
					TraverseDirectory(p.assign(path).append("/").append(fileinfo.name), files, format); 
				}
			}
			else
			{
			    std::string x;
			    x="."+cutNext(p.assign(path).append("/").append(fileinfo.name),".");
                if (format==x||format=="")
                    files.push_back(p.assign(path).append("/").append(fileinfo.name));
			}
		} while (_findnext(hFile, &fileinfo) == 0);
		_findclose(hFile);
	}
}

class HY_Tbl
{
public:
    HY_Tbl(std::string fn);
    HY_Tbl();
    ~HY_Tbl();
    void load();
    std::vector<double>* row(size_t ir);
    std::vector<double>* col(std::string cn);
    std::vector<double> col_decent(std::string cn);
    std::vector<double> col_norm(std::string cn);
    //std::vector<std::string> names(); ///column title
    std::vector<HY_PAIR> names(); ///column title
    size_t rows();
    size_t cols();
    std::vector<double>& operator[](std::string cn);
    std::vector<double>& operator[](int);
    void setIndex(std::string name);
    std::string index();
    float meanWL();
    void clip_rows(int i, int j, std::vector< std::vector<double>>& m);
    void add_column(std::string name,std::vector<double> v);
    void add_row(int i,std::string name);
    void create_rows_title(int n);
    void exportTo(std::string fn);
    std::vector<size_t> sort_indexes();
    std::vector<double> stats();
    
    
private:
    //用于存储行向量，每一行第一个元素无效(行标题元素)
    std::vector< std::vector < double > > _rows;
    std::vector< std::vector < double> > _cols;
    std::vector< std::string > _incolsname;  ///输入列的名字，按插入顺序
    //std::map<std::string,int,SortMapByChannel> _colsname; ///整数代表插入顺序
    std::map<std::string, int> _colsname; ///整数代表插入顺序
    //行标题
    std::vector< std::string > _inrowsname; //输入行的名字
    std::map<std::string,int> _rowsname; ///整数代表插入顺序
    std::string _fname;
    std::string _InxName;
    float _meanWL;
    std::vector<size_t> _sortInx;
    std::vector<STATS> _colstats;   ///每列统计量（按每channel）
private:
    bool cmpRowName(std::string l1, std::string r1)
    {
        int ch1, ch2,det;
       
        sscanf(l1.c_str(), "samp_%d_%d", &det, &ch1);
        sscanf(r1.c_str(), "samp_%d_%d", &det, &ch2);
        return ch1 < ch2;
    }
};
HY_Tbl::HY_Tbl(std::string fn)
{
    _fname=fn;
    _InxName="#Wavelength";
    _meanWL=-1.0;
}
HY_Tbl::HY_Tbl()
{
    _InxName="#Wavelength";
    _meanWL=-1.0;
}
HY_Tbl::~HY_Tbl()
{
}
void HY_Tbl::setIndex(std::string fname)
{
    _InxName=fname;
}
std::string HY_Tbl::index()
{
    return _InxName;
}
std::vector<size_t> HY_Tbl::sort_indexes()
{
    //std::vector<size_t> indx(_inrowsname.size());
    _sortInx= std::vector<size_t>(_inrowsname.size());
    std::iota(_sortInx.begin(), _sortInx.end(),0);
    std::vector<size_t>::iterator it = _sortInx.begin();
    it++;
    it++;
    //it++;
    sort(it, _sortInx.end(), [=](size_t i1, size_t i2) {return cmpRowName(_inrowsname[i1], _inrowsname[i2]); });
    return _sortInx;
}

float HY_Tbl::meanWL()
{
    if(_meanWL<0.0)
    {
        _meanWL=0.0;
        for (double w:*(col(_InxName)))
        {
            _meanWL+=w;
        }
        _meanWL/=col(_InxName)->size();
    }
    return _meanWL;
}
void HY_Tbl::load()
{
    FILE* fp=NULL;
    const char* sep="\t";

    char* sbuf=new char[STR_BUF_MAX];

    std::vector<double> vr;
    std::vector<double> vc;
    fp = fopen(_fname.c_str(), "r");

    while(fgets(sbuf,STR_BUF_MAX,fp)!=NULL)
    {
        char tbuf[64];
        char* token;

        if(sbuf[0]=='#')
        {
            token=strtok(sbuf+1,sep);
            while(NULL!=token)
            {
                _colsname.insert(std::pair<std::string,int>(token,_cols.size()));
                _cols.push_back(vc);
                token=strtok(NULL,sep);
                if (token != NULL)
                {
                    if (token[strlen(token) - 1] == '\n' ||
                        token[strlen(token) - 1] == '\r')
                    {
                        token[strlen(token) - 1] = 0x0;
                    }
                }
                
            }
            long cl = _colsname.size();
            vr=std::vector<double>(_colsname.size(),HY_UNVALID_VALUE);
        }
        else
        {
            token=strtok(sbuf,sep);
            size_t inx=0;
            while(NULL!=token)
            {
                vr[inx]=atof(token);
                _cols[inx].push_back(vr[inx]);
                //列序号增加
                inx++;
                token=strtok(NULL,sep);
                if(token!=NULL)
                {
                    if (token[strlen(token) - 1] == '\n' ||
                        token[strlen(token) - 1] == '\r')
                    {
                        token[strlen(token) - 1] = 0x0;
                    }
                   
                }
                
                                         
            }
            _rows.push_back(vr);
        }
  
    }

    if(NULL!=fp)
    {
        fclose(fp);
        fp=NULL;
    }
    if(NULL!=sbuf)
    {
        delete sbuf;
        sbuf=NULL;
    }
}
std::vector<double>* HY_Tbl::row(size_t ir)
{
    return &(_rows[ir]);
}
std::vector<double>* HY_Tbl::col(std::string cn)
{
    std::map<std::string,int>::iterator it;
    it=_colsname.find(cn);
    size_t ic=it->second;
    return &(_cols[ic]);
}
std::vector<double> HY_Tbl::col_decent(std::string cn)
{
    std::map<std::string, int>::iterator it;
    it = _colsname.find(cn);
    size_t ic = it->second;
    std::vector<double> cols = _cols[ic];
    double s = 0.0;
    for (double iv : cols)
    {
        s += iv;
    }
    s /= cols.size();
    _meanWL=s;
    for (int i = 0; i < cols.size(); i++)
    {
        cols[i] -= s;

    }
    return cols;

}
std::vector<double> HY_Tbl::col_norm(std::string cn)
{
    std::map<std::string, int>::iterator it;
    it = _colsname.find(cn);
    size_t ic = it->second;
    std::vector<double> cols = _cols[ic];
    double s = 0.0;
    for (double iv : cols)
    {
        if(iv>s)
           s = iv;
    }  
    for (int i = 0; i < cols.size(); i++)
    {
        cols[i] /= s;

    }
    return cols;
}
std::vector<double> HY_Tbl::stats()
{
    STATS st;
    double s1;
    uint32_t chsz;
    std::vector<double> rsig;
    for (auto pch : _cols)
    {
        st._mean = 0.0;
        st._min = 9999.0;
        st._max = -9999.0;
        st._sig = 0.0;
        chsz = pch.size();
        for (auto pwl : pch)
        {
            if (pwl > st._max)
            {
                st._max = pwl;
            }
            if (pwl < st._min)
            {
                st._min = pwl;
            }
            st._mean += pwl;
            st._sig += pwl * pwl;
        }
        st._mean /= chsz;
        st._sig /= chsz;
        st._sig = sqrt((st._sig-st._mean * st._mean)* chsz /(chsz -1));
        _colstats.push_back(st);
        rsig.push_back(st._sig / st._mean);
       
        
    }
    return rsig;
}
std::vector<double>& HY_Tbl::operator[](std::string cn)
{
    //printf("cn:%s\n",cn.c_str());
    std::map<std::string,int>::iterator it;
    it=_colsname.find(cn);
    assert(it!=_colsname.end());
    size_t ic=it->second;
    return _cols[ic];
}
std::vector<double>& HY_Tbl::operator[](int i)
{
    return _rows[i];
}

void HY_Tbl::clip_rows(int i,int j, std::vector< std::vector<double>>& m)
{
    std::vector<double> v(j-i+1,0.0);
    std::vector<double>::iterator it0;
    std::vector<double>::iterator it1;
    
    for (int ic=0;ic<_cols.size(); ic++)
    {
        m.push_back(v);
        it0=_cols[ic].begin()+i;
        it1=_cols[ic].begin()+j;
        
        m[ic].assign(it0,it1);
    }
}
void HY_Tbl::add_column(std::string name,std::vector<double> v)
{
    int inx=_cols.size();
    _colsname.insert(std::pair<std::string,int>(name,inx));
    _incolsname.push_back(name);
    _cols.push_back(v);
    int i=0;
    if(_rows.empty())
    {
        //当使用add_columns生成Tbl时，_rows第一行为无效行
        for(i=0;i<v.size();i++)
        {
            _rows.push_back(std::vector<double>(1,v[i]));
        }
    }
    else
    {
	    i=0;
	    for (std::vector<double>& r : _rows)
	    {
	        r.push_back(v[i]);
	        i++;
	    }
    }
}
void HY_Tbl::create_rows_title(int n)
{
    _inrowsname=std::vector<std::string>(n);
}
void HY_Tbl::add_row(int i,std::string name)
{
    _inrowsname[i]=name;
}
void HY_Tbl::exportTo(std::string fn)
{
    FILE* fp=NULL;
    size_t i,j;
    int iFlag = 0;

    char* buf=new char[STR_BUF_MAX]; 
    char sbuf[128];

   
    fp=fopen(fn.c_str(),"w");
    
    strcpy(buf,"#index\t");
    for(i=0;i<_incolsname.size()-1;i++)
    {
        sprintf(sbuf,"%s\t",_incolsname[i].c_str());
        strcat(buf,sbuf);
    }
    sprintf(sbuf,"%s\n",_incolsname[i].c_str());
    ///增加该channel是否为光谱采样点集中区域 1：是，0：否
    //sprintf(sbuf, "bInTestRegion\n");
    strcat(buf,sbuf);
    fprintf(fp,buf);
    //for(i=0;i<_rows.size();i++)
    for(auto si:_sortInx)
    {
        //strcpy(buf,_inrowsname[i].c_str());
        //skip unvalide line,#WAVELENGTH,mean_centroid
        if (si == 0 || si==1)
            continue;
        
        sprintf(buf,"%s\t",_inrowsname[si].c_str());
        for(j=0;j<_rows[si].size()-1;j++)
        {
            if(fabs(_rows[si][j]-HY_UNVALID_VALUE)<1.0E-5)
            {
                sprintf(sbuf,"bad_elem\t",_rows[si][j]);
            }
            else
            {
                sprintf(sbuf,"%.6f\t",_rows[si][j]);
            }
            strcat(buf,sbuf);
        }
        if(fabs(_rows[si][j]-HY_UNVALID_VALUE)<1.0E-5)
        {
            sprintf(sbuf,"bad_elem\n",_rows[si][j]);
        }
        else
        {
            sprintf(sbuf,"%.6f\n",_rows[si][j]);
        }
        //sprintf(sbuf, "%d\n", iFlag);
        strcat(buf,sbuf);
        fprintf(fp,buf);
    }

    
    if(NULL!=fp)
    {
        fclose(fp);
        fp=NULL;
    }
    if(NULL!=buf)
    {
        delete buf;
        buf=NULL;
    }
}
/*
std::vector<std::string> HY_Tbl::names()
{
    std::vector<std::string> name;
    std::map<std::string,int>::iterator it;
    for (it=_colsname.begin();it!=_colsname.end();it++)
    {
        name.push_back(it->first);
    }
    return name;
}
*/
std::vector<HY_PAIR> HY_Tbl::names()
{
    std::vector<HY_PAIR> name(_colsname.begin(),_colsname.end());
    
    return name;
}
size_t HY_Tbl::cols()
{
    return _cols.size();
}
size_t HY_Tbl::rows()
{
    return _rows.size();
}

class GAS_Tbl
{
public:
    GAS_Tbl()
    {
    }
    ~GAS_Tbl()
    {
    }
    std::vector<float>& operator [] (std::string title)
    {
        return m_data[title];
    }
    void setValue(std::string title,int line,float v)
    {
        m_data[title][line]=v;
    }
    void setX(std::string x)
    {
        m_index=x;
    }
    void addColumn(std::string title,std::vector<float> v)
    {
        m_data.insert({title,v});
        
    }
    void tranverse()
    {
        std::map<std::string, std::vector<float>>::iterator it;
        //std::string title;
        int j,i;
        
        if(m_matT.empty())
        {
            m_matT=std::vector<std::vector<float>> (m_data.begin()->second.size(),std::vector<float>(m_data.size(),0.0));
        }
        for(it=m_data.begin(),i=0;it!=m_data.end();it++,i++)
        {
        
            for(j=0;j<(*it).second.size();j++)
            {
                m_matT[j][i]=(*it).second[j];
            }
        }
    }
    void exportTo(std::string fn)
    {
        int i,j;
        std::string title;
        char* cont=new char[1024*1024*2];
        char sbuf[128];

        title = "#";
        std::map<std::string, std::vector<float>>::iterator it;
        for (it = m_data.begin(), i = 0; it != m_data.end(); it++, i++)
        {
            title += (*it).first;
            title += "\t";
        }
        title.replace(title.rfind("\t"), 1, "\n");
        FILE* fp=fopen(fn.c_str(),"w");
        fprintf(fp,title.c_str());
        //fprintf(fp,"\n");
        for(i=0;i<m_matT.size();i++)
        {
            strcpy(cont, "");
           for(j=0;j<m_matT[i].size()-1;j++)
           {
               sprintf(sbuf, "%.6f\t", m_matT[i][j]);
               strcat(cont, sbuf);
           } 
           sprintf(sbuf, "%.6f\n", m_matT[i][j]);
           strcat(cont, sbuf);
           fprintf(fp, cont);
        }
        if(NULL!=cont)
        {
            delete cont;
            cont=NULL;
        }
        fclose(fp);
        fp=NULL;
    }
private:
    //m_data 按列组织，{"title":std::vector<float>}
    std::map<std::string,std::vector<float>> m_data;
    //m_data 数据区转置，按行存储
    std::vector<std::vector<float>> m_matT;
    std::string m_index;
};

#endif
