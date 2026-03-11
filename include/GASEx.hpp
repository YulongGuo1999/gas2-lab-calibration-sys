#ifndef _HY_FY08_GAS_DATA_EX_H_
#define _HY_FY08_GAS_DATA_EX_H_
#pragma pack(1)
#include <stdint.h>
#include <vector>
#include <string>
#define PACK_BEGIN_FLAG 0xB4B45A5AAAAA8C8C
#define FRAME_BEGIN_FLAG 0x1100EEFF1100EEFF //uint64_t
#define GLB_MEM_LEN 2*1024*1024
enum MODE_SAMPLES
{
    MERGE_MODE_SAMPLES=38,
    RAW_MODE_SAMPLES=456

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

/***
 * @brief convert 3 byte to uint64_t
 ***/
inline uint32_t Byte3(uint8_t* p6)
{
    uint32_t v;
    uint32_t v1;
    v=p6[0];
    v=v<<16;
    v1=p6[1];
    v1=v1<<8;
    return v+v1+p6[2];
}
/***
 * @brief convert 6 byte to uint64_t
 ***/
inline uint64_t Byte6(uint8_t* p6)
{
    uint64_t v;
    uint64_t v1;
    v=p6[0];
    v=v<<40;
    v1=p6[1];
    v1=v1<<32;
    return v+v1+(p6[2]<<24)+(p6[3]<<16)+(p6[4]<<8)+p6[5];
}
/***
 * @brief convert 6 byte to int64_t,with complement
 ***/
inline int64_t Char6(uint8_t* p6)
{
    int64_t v;
    int64_t v1;
    v=p6[0]&0x80; //sign bit
    v1=p6[0]&0x7F;
    v=(v+((~v1) & 0x7F));
        v=v<<40;
    v1=p6[1];
    v1 = v1 << 32;
    v1 = v1 + ((uint32_t)p6[2] << 24);
    v1 = v1 + ((uint32_t)p6[3] << 16);
    v1 = v1 + ((uint32_t)p6[4] << 8);
    v1=v1+(uint32_t)p6[5];
    v1 = (~v1) & 0xFFFFFFFFFF;
    //reverse code
    v = v + v1;
    //complemet code
    v1 = (v & 0x7FFFFFFFFFFF)+1;
    v1 = v1 + (v&0x800000000000);
    return v1;
}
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
    uint8_t J2000_days_1[2];
    uint8_t J2000_ms_1[4];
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
typedef struct _GAS_PACK_HEADER
{
    uint64_t _frame_syn_code; //0xB4B45A5AAAAA8C8C
    uint32_t _frame_cnt;
    uint32_t _pack_len;
    uint8_t _band_num;
    uint8_t _pix_mode; //00H:合并 11H:全像素
    ENG_PARAM _eng_param;

    _GAS_PACK_HEADER& operator=(GAS_PACK_HEADER_RAW& raw)
    {
        _frame_syn_code=raw._frame_syn_code;
        _frame_cnt=Byte3(raw._frame_cnt);
        _pack_len=Byte3(raw._pack_len);
        _band_num=raw._band_num;
        _pix_mode=raw._pix_mode;
        return *this;

    }
    _GAS_PACK_HEADER()
    {

    }
    _GAS_PACK_HEADER(GAS_PACK_HEADER_RAW raw)
    {
        *this = raw;
    }
}GAS_PACK_HEADER;
class FY3GASPACK
{
public:
    FY3GASPACK()
    {
        m_glb_buf1=NULL;
        m_fp=NULL;


    }
    
    FY3GASPACK(std::string fn)
    {
        FY3GASPACK();
        m_glb_buf1 = new uint8_t[GLB_MEM_LEN];
        m_cur_band = B1;
        load(fn);
    }
    ~FY3GASPACK()
    {
        if(NULL!=m_glb_buf1)
        {
            delete m_glb_buf1;
            m_glb_buf1=NULL;
        }
        if(NULL!=m_fp)
        {
            fclose(m_fp);
            m_fp=NULL;
        }
    }
    void load(std::string fn)
    {
        m_packfn=fn;
        m_fp=fopen(fn.c_str(),"rb");
    }
    uint8_t band()
    {
        return m_cur_band;
    }
    /**
     * @brief 设置当前帧（解析数据包）的谱段，并修改光谱缓冲区指针
     **/
    void setCurBand(BAND_NAME bn)
    {
        m_cur_band=bn;
        if(bn==B1)
        {
            m_SpecBuf=&m_glb_B1_frm;
        }
        if(bn==B2)
        {
            m_SpecBuf= &m_glb_B2_frm;
        }
        if(bn==B3)
        {
            m_SpecBuf= &m_glb_B3_frm;
        }
        if(bn==B4)
        {
            m_SpecBuf= &m_glb_B4_frm;
        }
    }
public:
    inline bool FindPackHeader();
    inline bool FindFrameHeader();
    inline uint16_t ReadOneSpec();
    std::vector<std::vector<std::vector<uint16_t>>>* BandData(BAND_NAME bn);
    void exportTo(std::string fn,BAND_NAME bn);
    uint32_t lines(BAND_NAME bn);
    
private:
	uint8_t* m_glb_buf1;
    uint8_t m_cur_band; //0x11,0x22,0x33,0x44
    std::vector<std::vector<uint16_t>>* m_SpecBuf;
	///光谱数据buffer
    std::vector<std::vector<uint16_t>> m_glb_B1_frm;
	std::vector<std::vector<uint16_t>> m_glb_B2_frm;
	std::vector<std::vector<uint16_t>> m_glb_B3_frm;
	std::vector<std::vector<uint16_t>> m_glb_B4_frm;

    ///光谱数据集
    std::vector<std::vector<std::vector<uint16_t>>> m_B1_DataSet;
    std::vector<std::vector<std::vector<uint16_t>>> m_B2_DataSet;
    std::vector<std::vector<std::vector<uint16_t>>> m_B3_DataSet;
    std::vector<std::vector<std::vector<uint16_t>>> m_B4_DataSet;


    FILE* m_fp;
    std::string m_packfn;
    
    GAS_PACK_HEADER m_cur_header;
private:
    bool FindFrame(FILE* fp,uint64_t code);
    uint16_t ReadOneSpecFrame(FILE* fp, std::vector<std::vector<uint16_t>>& mSpec, uint8_t bandnum = 0x11, uint8_t pixmode = 0x00);
};
bool FY3GASPACK::FindFrame(FILE* fp,uint64_t code)
{
    const uint32_t sz=GLB_MEM_LEN;
    uint64_t* p64;
    uint8_t* buf = NULL;
    buf= m_glb_buf1;
    bool bFind = false;
    int i;
    size_t rsz;
    while (!bFind)
    {
        rsz=fread(buf, sizeof(char), sz, fp);
        if (rsz > 8)
        {
            for (i = 0; i < rsz - 8; i++)
            {
                p64 = (uint64_t*)(buf + i);
                if (*p64 == code)
                {
                    /// <summary>
                    /// 第fp-rsz+i位置为帧起始
                    /// </summary>
                    /// <param name="fp"></param>
                    fseek(fp, i - rsz, SEEK_CUR);
                    bFind = true;
                  
                    return bFind;
                }

            }
            fseek(fp, -7, SEEK_CUR);
        }
        else
        {
        
            return bFind;
        }
    }
}
inline bool FY3GASPACK::FindPackHeader()
{
    
    GAS_PACK_HEADER_RAW header_raw;

    if(FindFrame(m_fp,PACK_BEGIN_FLAG))
    {
        fread(&header_raw,sizeof(header_raw),1,m_fp);
        m_cur_header=header_raw;
        setCurBand((BAND_NAME)(m_cur_header._band_num));
        return true;
    }
    return false;
}
inline bool FY3GASPACK::FindFrameHeader()
{
    return FindFrame(m_fp,FRAME_BEGIN_FLAG);
}
/**
 * @comment 
 */
uint16_t FY3GASPACK::ReadOneSpecFrame(FILE* fp,std::vector<std::vector<uint16_t>>& mSpec,uint8_t bandnum,uint8_t pixmode)
{
    size_t samples,channels;
    int i;
    uint16_t rLineCnt = 0;
    uint8_t* prLineCnt=(uint8_t*)(&rLineCnt);
    if( bandnum == B1||
        bandnum == B2||
        bandnum == B3||
        bandnum == B4)
    {
    ///B1
	    if(bandnum==B1)
	    {
	        channels=B1_CHANNEL_SIZE;
	    }
	    ///B2
	    if(bandnum==B2)
	    {
	        channels=B2_CHANNEL_SIZE;
	    }
	    ///B3,文档中有问题 0x11
	    if(bandnum==B3)
	    {
	        channels=B3_CHANNEL_SIZE;
	    }
	    ///B4,文档中有问题 0x11
	    if(bandnum==B4)
	    {
	        channels=B4_CHANNEL_SIZE;
	    }
    }
    else
    {
        printf("bandnum is bad parameter in %s:%d\n",__func__,__LINE__);
    }
    if(pixmode== MERGE || pixmode==RAW)
    {
	    if(pixmode==MERGE)
	    {
	        samples=MERGE_MODE_SAMPLES;
	    }
	    if(pixmode==RAW)
	    {
	        samples=RAW_MODE_SAMPLES;
	    }

    }
    else
    {
        printf("pixmode is bad parameter %s:%d\n",__func__,__LINE__);
    }

    if(mSpec.empty())
    {
        std::vector<uint16_t> vtmp(channels);

        for(i=0;i<samples;i++)
        {
            mSpec.push_back(vtmp);
        }
    }
    else
    {
        if(mSpec.size()!=samples ||
           mSpec[0].size()!=channels)
        {
            mSpec.clear();
	        std::vector<uint16_t> vtmp(channels);
	        for(i=0;i<samples;i++)
	        {
	            mSpec.push_back(vtmp);
	        }
        }
    }
    uint8_t lineflag[8];
    uint8_t linecnt[4];
    
    for(i=0;i<samples;i++)
    {
        fread(lineflag,1,sizeof(lineflag),fp);
        fread(linecnt,1,sizeof(linecnt),fp);
        rLineCnt = (linecnt[0]<<8);
        rLineCnt += linecnt[1];
        fread(mSpec[i].data(),channels,sizeof(uint16_t),fp);
        printf("read %d samples spectrum data\n", rLineCnt);
    }
    return rLineCnt;
}
uint16_t FY3GASPACK::ReadOneSpec()
{
    uint16_t lns=0;
    lns=ReadOneSpecFrame(m_fp,(*m_SpecBuf),m_cur_header._band_num,m_cur_header._pix_mode);
    if(m_cur_header._band_num==B1)
    {
        m_B1_DataSet.push_back(*m_SpecBuf);
    }
    if(m_cur_header._band_num==B2)
    {
        m_B2_DataSet.push_back(*m_SpecBuf);
    }
    if(m_cur_header._band_num==B3)
    {
        m_B3_DataSet.push_back(*m_SpecBuf);
    }
    if(m_cur_header._band_num==B4)
    {
        m_B4_DataSet.push_back(*m_SpecBuf);
    }
    return lns;
}
std::vector<std::vector<std::vector<uint16_t>>>* FY3GASPACK::BandData(BAND_NAME bn)
{
    if(bn==B1)
    {
        return &m_B1_DataSet;
    }
    if(bn==B2)
    {
        return &m_B2_DataSet;
    }
    if(bn==B3)
    {
        return &m_B3_DataSet;
    }
    if(bn==B4)
    {
        return &m_B4_DataSet;
    }
}
void FY3GASPACK::exportTo(std::string fn,BAND_NAME bn)
{
    FILE* fp=fopen(fn.c_str(),"wb");
    int i,j,k;
    std::vector<std::vector<std::vector<uint16_t>>>* pds=&m_B1_DataSet;
    if(bn==B1)
    {
        pds=&m_B1_DataSet;
    }
    if(bn==B2)
    {
        pds=&m_B2_DataSet;
    }
    if(bn==B3)
    {
        pds=&m_B3_DataSet;
    }
    if(bn==B4)
    {
        pds=&m_B4_DataSet;
    }
    for(i=0;i<(*pds).size();i++)
    ///line
    {
        for(j=0;j<(*pds)[i].size();j++)
        ///samples
        {
            fwrite((*pds)[i][j].data(), sizeof(uint16_t), (*pds)[i][j].size(), fp);
        }
    }
    if (NULL!=fp)
    {
        fclose(fp);
        fp=NULL;
    }
}
uint32_t FY3GASPACK::lines(BAND_NAME bn)
{
    if(bn==B1)
    {
        return m_B1_DataSet.size();
    }
    if(bn==B2)
    {
        return m_B2_DataSet.size();
    }
    if(bn==B3)
    {
        return m_B3_DataSet.size();
    }
    if(bn==B4)
    {
        return m_B4_DataSet.size();
    }
}
#pragma pack()
#endif
