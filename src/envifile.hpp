#ifndef _HY_ENVI_FILE_HPP_
#define _HY_ENVI_FILE_HPP_
#include <string>
#include <stdlib.h>
#include <stdio.h>
#include <vector>
#include <ctype.h>
#include "utility.h"
using namespace std;
#pragma warning(disable:4819,4267,4305,4477)
#if defined(_WIN32)||defined(_WIN64)||defined(WINDOWS)
#pragma pack(push,1)
#else
#pragma pack(1)
#endif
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
    std::string _mapinfo="";
    std::vector<string> _bandnames;
    std::vector<float> _wavelength;
    std::vector<float> _fwhm;
    std::string projstr(std::vector<FLTPROJPARA> vp)
    //coordinate system std::string = {PROJCS["UTM_Zone_13N",GEOGCS["GCS_North_American_1927",DATUM["D_North_American_1927",SPHEROID["Clarke_1866",6378206.4,294.9786982]],PRIMEM["Greenwich",0.0],UNIT["Degree",0.0174532925199433]],PROJECTION["Transverse_Mercator"],PARAMETER["False_Easting",500000.0],PARAMETER["False_Northing",0.0],PARAMETER["Central_Meridian",-105.0],PARAMETER["Scale_Factor",0.9996],PARAMETER["Latitude_Of_Origin",0.0],UNIT["Meter",1.0]]}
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
            if(fn.find(".img")!=-1)
                ftmp=fn.substr(0,fn.find(".img"))+".hdr";
            if(fn.find(".IMG")!=-1)
                ftmp=fn.substr(0,fn.find(".IMG"))+".HDR";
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
                _interleave=strlwr(b1);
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
		fprintf(fp, "file type = %s\n",_filetype.c_str());
		//1:Byte 2 : signed short 3 : signed long 4 : float 5 : double
		//6:2x32 comp 9: 2x64 comp 12: ushort 13:ulong 14 signed longlong 15 ulonglong
		
        ///mapinfo
        if(_mapinfo.compare("")!=0)
        {
            
        }
        fprintf(fp, "interleave = %s\n",strlwr((char*)(_interleave.c_str())));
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
struct TargetInfo
{
	unsigned char  iValid;    //0：无效 1：正常；2：跟踪不稳定；3：预测；
	         char  iTsn;      //-1：无效（小于0无效），从0开始   相同编号一定是同一目标
	unsigned short ix;       //像素脱靶量X	单位：0.1像素  图像左上角位坐标原点
	unsigned short iy;       //像素脱靶量Y	单位：0.1像素  图像左上角位坐标原点
	unsigned short iRcTarX;  //跟踪目标外接矩形左上角X,图像左上角为原点，X向右为正，Y向下为正, 像素
	unsigned short iRcTarY;  //跟踪目标外接矩形左上角X,图像左上角为原点，X向右为正，Y向下为正, 像素
	unsigned int   iRcTarW;    //跟踪目标外接矩形宽度,像素
	unsigned int   iRcTarH;    //跟踪目标外接矩形高度,像素
	unsigned short iMaxGray; //目标最大灰度	灰度值
	unsigned short iMinGray; //目标最小灰度	灰度值
	unsigned short iMeanGray;//目标平均灰度	灰度值
	unsigned short iBkgGray; //目标邻域背景	灰度值
	unsigned short iReserve; //预留
	  unsigned int iTarA;    //目标合成值A	D0~D30为有效值，当量：0.00125″    D31:0为正，1为负
	  unsigned int iTarE;    //目标合成值E	D0~D30为有效值，当量：0.00125″    D31:0为正，1为负
      unsigned int iPreTarA; //目标预测合成值A	D0~D30为有效值，当量：0.00125″D31:0为正，1为负
	  unsigned int iPreTarE; //目标预测合成值E	D0~D30为有效值，当量：0.00125″D31:0为正，1为负
	  unsigned int iTarArea;   //面积	单位：像素
	         float fAxisDir;   //主轴方向	单位：度
	unsigned short iStarRank;//目标测量星等	单位：0.01星等，无效填全F
	unsigned int   iDistance;//目标测量距离	单位：米  无距离值填0
    unsigned char  iTargetType;  //目标类型 0：未知 1：固定翼飞机 2：旋翼飞机 3：固定翼机射弹 4：旋翼机射弹 5：固定翼抛弹 6：机抛弹点火 7：地地导弹 8：火焰弹 9：子母弹 10：火箭 11：巡航弹 12：舰船 13：坦克 14：汽车 15：建筑 16：星体 17：炮导 18：方位标 19：气球 20：地面白目标
};
struct EnvInfo
{
    unsigned int iSunA;                        //太阳方位，当量: 0.00125秒，D0~D30有效，无效为全F
    unsigned int iSunE;                    //太阳俯仰，当量: 0.00125秒，D0~D30有效，D31：0为正，1为负，无效为全F
    unsigned int iMoonA;                   //月亮方位，当量: 0.00125秒，D0~D30有效，无效为全F
    unsigned int iMoonE;                   //月亮俯仰，当量: 0.00125秒，D0~D30有效，D31：0为正，1为负，无效为全F

    short iTemperature;                    //地面温度，单位：0.1摄氏度
    short iHumidity;                       //地面相对湿度，单位：0.1%
    short iPressure;                       //大气压力，单位：0.1mbar
    unsigned short iWindSpeed;             //风速，单位：0.1m/s

    short iWindDirection;                  //风向，单位：0.1度

    unsigned short iGroundVisibility;      //地面能见度，单位：0.1km
    unsigned short iCloudage;              //云量，百分比 0~100

    unsigned short iAtmosCoherncLength;    //大气相干长度，单位0.1cm
    short iDewPointTemp;                   //地面露点温度，单位：0.1摄氏度

    unsigned int iVisibilityOneMinute;			//平均能见度(1min)，单位：0.1m
    unsigned int iVisibilityTenMinute;			//平均能见度(10min)，单位：0.1m

    unsigned int iRainfall;					//累计雨量，单位：0.1mm

};

struct EX_ENVIMETA:ENVIMETA
{
public:
	char _imageTime[32];
    float _middlewl;
    int _gain =1;
    int _it =128;
    int _fr =100;
    float _BBKT=300;
    float _emissity=0.98;
    int _tarNum=0;
    int _deltaX=-1;
    int _deltaY=-1;
    std::string _ProdType="Original";
    ///2022-11-24 added by H.Y
    unsigned long _iCoderA; //设备指向A	D0~D30为有效值，当量：0.00125″D31:0为正，1为负
    unsigned long _iCoderE; //设备指向E	D0~D30为有效值，当量：0.00125″D31:0为正，1为负
    unsigned long _iDeltA; //像素当量A	单位：0.001秒
    unsigned long _iDeltE; //像素当量E	单位：0.001秒
    unsigned long _iDataTimeMs; //时间毫秒	该帧时刻的当日北京时间（24h制）单位：1ms
    float _SNR; //信噪比
    float _fNRSS; //单帧清晰度，NRSS评价结果0~1之间
    float _directDeg; //运动的主轴方向 单位：度 范围：0-360
    char _isOcclude;	                        //目标前方是否存在遮挡 1:遮挡
    char _bImQualityValid; //单帧清晰度是否有效
    unsigned short _iTarTrackNum; //有效跟踪目标总数，包含主目标和次目标的总个数
    long _iDetectNum; //当前检测目标数目:
    /// end 2022-11-24
    unsigned char _mainTarType;
    /// added by H.Y
    unsigned int _iSunA;                        //太阳方位，当量: 0.00125秒，D0~D30有效，无效为全F
    unsigned int _iSunE;                    //太阳俯仰，当量: 0.00125秒，D0~D30有效，D31：0为正，1为负，无效为全F
    unsigned int _iMoonA;                   //月亮方位，当量: 0.00125秒，D0~D30有效，无效为全F
    unsigned int _iMoonE;                   //月亮俯仰，当量: 0.00125秒，D0~D30有效，D31：0为正，1为负，无效为全F

    short _iTemperature;                    //地面温度，单位：0.1摄氏度
    short _iHumidity;                       //地面相对湿度，单位：0.1%
    short _iPressure;                       //大气压力，单位：0.1mbar
    unsigned short _iWindSpeed;             //风速，单位：0.1m/s

    short _iWindDirection;                  //风向，单位：0.1度

    unsigned short _iGroundVisibility;      //地面能见度，单位：0.1km
    unsigned short _iCloudage;              //云量，百分比 0~100

    unsigned short _iAtmosCoherncLength;    //大气相干长度，单位0.1cm
    short _iDewPointTemp;                   //地面露点温度，单位：0.1摄氏度

    unsigned int _iVisibilityOneMinute;			//平均能见度(1min)，单位：0.1m
    unsigned int _iVisibilityTenMinute;			//平均能见度(10min)，单位：0.1m

    unsigned int _iRainfall;					//累计雨量，单位：0.1mm

    /// end added
    /// added by H.Y 2023-05-06
    ///
    unsigned int _subType; //0:无效 1：default 成像 2：自校准 4：双黑体  8:反射体 16：单黑体（原始定标模式）
    long int _HCX;
    long int _HCY;
    long int _LCX;
    long int _LCY;
    float _HRad;
    float _LRad;
    float _HIndex;
    float _LIndex;
    long int _GrpNum;
    TargetInfo _tarinfo[11];
	
    void load(std::string fn)
    {

        //std::string b1=toMB(fn.c_str());
        std::string b1=fn;

        ENVIMETA::load(b1);


        char buf[1024];
        char fn1[1024];
        char* tokens=NULL;
        std::string ftmp;
        int i;
        FILE* fp=NULL;
        if((b1.rfind(".hdr")!=-1)
                ||b1.rfind(".HDR")!=-1)
        {
            fp = fopen(b1.c_str(), "r");
        }
        else if((b1.rfind(".dat")!=-1)
                ||b1.rfind(".DAT")!=-1)
        {
            std::string ftmp;
            if(b1.find(".dat")!=-1)
                ftmp=b1.substr(0,b1.find(".dat"))+".hdr";
            if(fn.find(".DAT")!=-1)
                ftmp=b1.substr(0,b1.find(".DAT"))+".HDR";
            fp = fopen(ftmp.c_str(), "r");
        }
        else
        {
            std::string ftmp;
            if(b1.find(".img")!=-1)
                //ftmp=b1.substr(0,b1.find(".img"))+".hdr";
                sprintf(fn1,"%s.hdr",b1.substr(0,b1.find(".img")).c_str());
            if(fn.find(".IMG")!=-1)
                //ftmp=b1.substr(0,b1.find(".IMG"))+".HDR";
                sprintf(fn1,"%s.HDR",b1.substr(0,b1.find(".IMG")).c_str());
            //fp = fopen(ftmp.c_str(), "r");
            fp=fopen(fn1,"r");

        }
        while(NULL!=fgets(buf,1024,fp))
        {
            if(NULL!=strstr(buf,"middle wave length = "))
            {
                sscanf(buf,"middle wave length =%f",&_middlewl);
            }
            if(NULL!=strstr(buf,"gain = "))
            {
                sscanf(buf,"gain = %d",&_gain);
            }
            if(NULL!=strstr(buf,"integrate time = "))
            {
                sscanf(buf,"integrate time = %d",&_it);         ///microsecond
            }
            if(NULL!=strstr(buf,"focal range = "))
            {
                sscanf(buf,"focal range = %d",&_fr);         ///microsecond
            }
            ///2023-02-04 added by H.Y
            if(NULL!=strstr(buf,"Product Type = "))
            {

                char b1[512];
                //strcpy(buf+15,b1);
                sscanf(buf,"Product Type = %s",b1);
                _ProdType=b1;
            }
            ///2022-11-24 added by H.Y
            if(NULL!=strstr(buf,"iCoderA = "))
            {
                sscanf(buf,"iCoderA = %d",&_iCoderA);
            }
            if(NULL!=strstr(buf,"iCoderE = "))
            {
                sscanf(buf,"iCoderE = %d",&_iCoderE);
            }
            if(NULL!=strstr(buf,"iDeltA = "))
            {
                sscanf(buf,"iDeltA = %d",&_iDeltA);
            }
            if(NULL!=strstr(buf,"iDeltE = "))
            {
                sscanf(buf,"iDeltE = %d",&_iDeltE);
            }
            if(NULL!=strstr(buf,"iDataTimeMs = "))
            {
                sscanf(buf,"iDataTimeMs = %d",&_iDataTimeMs);
            }
            if(NULL!=strstr(buf,"iTarTrackNum = "))
            {
                sscanf(buf,"iTarTrackNum = %d",&_iTarTrackNum);
            }
            if(NULL!=strstr(buf,"iDetectNum = "))
            {
                sscanf(buf,"iDetectNum = %d",&_iDetectNum);
            }
            if(NULL!=strstr(buf,"SNR = "))
            {
                sscanf(buf,"SNR = %f",&_SNR);
            }
            if(NULL!=strstr(buf,"fNRSS = "))
            {
                sscanf(buf,"fNRSS = %f",&_fNRSS);
            }
            if(NULL!=strstr(buf,"directDeg = "))
            {
                sscanf(buf,"directDeg = %f",&_directDeg);
            }
            if(NULL!=strstr(buf,"bImQualityValid = "))
            {
                sscanf(buf,"bImQualityValid = %d",&_bImQualityValid);
            }
            if(NULL!=strstr(buf,"isOcclude = "))
            {
                sscanf(buf,"isOcclude = %d",&_isOcclude);
            }
            /// end 2022-11-24
            if(NULL!=strstr(buf,"blackbold KT = "))
            {
                sscanf(buf,"blackbold KT = %f",&_BBKT);
            }
            if(NULL!=strstr(buf,"emissity = "))
            {
                sscanf(buf,"emissity = %f",&_emissity);
            }
            if(NULL!=strstr(buf,"target count ="))
            {
                sscanf(buf,"target count = %d",&_tarNum);
            }
            if(NULL!=strstr(buf,"target deltaX ="))
            {
                sscanf(buf,"target deltaX =%d",&_deltaX);
            }
            if(NULL!=strstr(buf,"target deltaY ="))
            {
                sscanf(buf,"target deltaY =%d",&_deltaY);
            }
            if(NULL!=strstr(buf,"target mainTargType ="))
            {
                sscanf(buf,"target mainTargType =%c",&_mainTarType);
            }
		
            if(NULL!=strstr(buf,"sun auz = "))
            {
                sscanf(buf,"sun auz = %d",&_iSunA);
            }
            if(NULL!=strstr(buf,"sun elv = "))
            {
                sscanf(buf,"sun elv = %d",&_iSunE);
            }
            if(NULL!=strstr(buf,"moon auz = "))
            {
                sscanf(buf,"moon auz = %d",&_iMoonA);
            }
            if(NULL!=strstr(buf,"moon elv = "))
            {
                sscanf(buf,"moon elv = %d",&_iMoonE);
            }
            if(NULL!=strstr(buf,"air temperature = "))
            {
                sscanf(buf,"air temperature = %d",&_iTemperature);
            }
            if(NULL!=strstr(buf,"air humidity = "))
            {
                sscanf(buf,"air humidity = %d",&_iHumidity);
            }
            if(NULL!=strstr(buf,"air pressure = "))
            {
                sscanf(buf,"air pressure = %d",&_iPressure);
            }
            if(NULL!=strstr(buf,"wind speed = "))
            {
                sscanf(buf,"wind speed = %d",&_iWindSpeed);

            }
             if(NULL!=strstr(buf,"wind dir = "))
            {
                sscanf(buf,"wind dir = %d",&_iWindDirection);

            }
            if(NULL!=strstr(buf,"ground visibility = "))
            {
                sscanf(buf,"ground visibility = %d",&_iGroundVisibility);
            }
            if(NULL!=strstr(buf,"cloud rate = "))
            {
                sscanf(buf,"cloud rate = %d",&_iCloudage);
            }
            if(NULL!=strstr(buf,"dewpoint temp = "))
            {
                sscanf(buf,"dewpoint temp = %d",&_iDewPointTemp);
            }
            if(NULL!=strstr(buf,"vis one min = "))
            {
                sscanf(buf,"vis one min = %d",&_iVisibilityOneMinute);
            }

            if(NULL!=strstr(buf,"vis ten min = "))
            {
                sscanf(buf,"vis ten min = %d",&_iVisibilityTenMinute);
            }

            if(NULL!=strstr(buf,"rain fall = "))
            {
                sscanf(buf,"rain fall = %d",&_iRainfall);
            }


            if(NULL!=strstr(buf,"subtype = "))
            {
                sscanf(buf,"subtype = %d",&_subType);
            }
            if(NULL!=strstr(buf,"HCX = "))
            {
                sscanf(buf,"HCX = %d",&_HCX);
            }
            if(NULL!=strstr(buf,"HCY = "))
            {
                sscanf(buf,"HCY = %d",&_HCY);
            }
            if(NULL!=strstr(buf,"LCX = "))
            {
                sscanf(buf,"LCX = %d",&_LCX);
            }
            if(NULL!=strstr(buf,"LCY = "))
            {
                sscanf(buf,"LCY = %d",&_LCY);
            }

            if(NULL!=strstr(buf,"_HRad = "))
            {
                sscanf(buf,"_HRad = %f",&_HRad);
            }
            if(NULL!=strstr(buf,"_LRad = "))
            {
                sscanf(buf,"_LRad = %f",&_LRad);
            }
            if(NULL!=strstr(buf,"_HIndex = "))
            {
                sscanf(buf,"_HIndex = %f",&_HIndex);
            }
            if(NULL!=strstr(buf,"_LIndex = "))
            {
                sscanf(buf,"_LIndex = %f",&_LIndex);
            }

            if(NULL!=strstr(buf,"target info = {"))
            {
                fgets(buf,1024,fp);
                if(buf[0]=='}')
                    continue;
                tokens=strtok(buf,"]");
                i=0;
                while(NULL!=tokens)
                {
                    if(tokens[0]=='[')
			        {
			            sscanf(tokens+1,"%d,%d,%d,%d,%d",&(_tarinfo[i].iRcTarX),&(_tarinfo[i].iRcTarY),&(_tarinfo[i].iRcTarW),&(_tarinfo[i].iRcTarH),&(_tarinfo[i].iDistance));
			        }
			        else
			        {
			            sscanf(tokens+2,"%d,%d,%d,%d,%d",&(_tarinfo[i].iRcTarX),&(_tarinfo[i].iRcTarY),&(_tarinfo[i].iRcTarW),&(_tarinfo[i].iRcTarH),&(_tarinfo[i].iDistance));
			        }
                    i++;
			        tokens=strtok(NULL,"]");
                }

            }

        }
        fclose(fp);

    }


    void output()
    {
        ENVIMETA::output();
        int i;
		//QString s1 = QString(fn.c_str());
		//char b1[1024];
		//toLocalCar(s1, b1);
        printf("gain = %d\n",_gain);
        printf("integrate time = %d\n",_it);
        printf("blackbold KT = %f\n",_BBKT);
        printf("emissity = %f\n",_emissity);
		printf("target count = %d\n",_tarNum);
        printf("target deltaX = %d\n",_deltaX);
        printf("target deltaY = %d\n",_deltaY);
        printf("target mainTargType = %d\n",_mainTarType);
        printf("target info = {\n");
        for(i=0;i<_tarNum-1;i++)
        {
            printf("[%d,%d,%d,%d,%d],",_tarinfo[i].iRcTarX,_tarinfo[i].iRcTarY,_tarinfo[i].iRcTarW,_tarinfo[i].iRcTarH,_tarinfo[i].iDistance);
        }
        if(i>0)
        {
            printf("[%d,%d,%d,%d,%d]\n",_tarinfo[i].iRcTarX,_tarinfo[i].iRcTarY,_tarinfo[i].iRcTarW,_tarinfo[i].iRcTarH,_tarinfo[i].iDistance);
        }
 
        printf("}");
        printf("\n");
        
    }
    void output(std::string fn)
    {
        ENVIMETA::output(fn);
        int i;
		//QString s1 = QString(fn.c_str());
		//char b1[1024];
		//toLocalCar(s1, b1);
        //std::string b1=toMB(fn.c_str());
        std::string b1=fn;
        FILE* fp=fopen(b1.c_str(),"a+");
        fseek(fp,0,SEEK_END);
		fprintf(fp, "imageTime = %s\n", _imageTime);
		fprintf(fp, "middle wave length = %f\n", _middlewl);
        fprintf(fp, "gain = %d\n",_gain);
        fprintf(fp, "integrate time = %d\n",_it);
        fprintf(fp, "Product Type = %s\n",_ProdType.c_str());
        fprintf(fp, "focal range = %d\n",_fr);
        fprintf(fp, "blackbold KT = %f\n",_BBKT);
        fprintf(fp, "emissity = %f\n",_emissity);
        fprintf(fp, "iCoderA = %d\n",_iCoderA);
        fprintf(fp, "iCoderE = %d\n",_iCoderE);
        fprintf(fp, "iDeltA = %d\n",_iDeltA);
        fprintf(fp, "iDeltE = %d\n",_iDeltE);
        fprintf(fp, "iiDataTimeMs = %d\n",_iDataTimeMs);
        fprintf(fp, "iiTarTrackNum = %d\n",_iTarTrackNum);
        fprintf(fp, "iiDetectNum = %d\n",_iDetectNum);
        fprintf(fp, "iSNR = %d\n",_SNR);
        fprintf(fp, "ifNRSS = %d\n",_fNRSS);
        fprintf(fp, "idirectDeg = %d\n",_directDeg);
        fprintf(fp, "isOcclude = %d\n",_isOcclude);
        fprintf(fp, "bImQualityValid = %d\n",_bImQualityValid);
		fprintf(fp, "target count = %d\n",_tarNum);
        fprintf(fp, "target deltaX = %d\n",_deltaX);
        fprintf(fp, "target deltaY = %d\n",_deltaY);
        fprintf(fp, "target mainTargType = %d\n",_mainTarType);
        fprintf(fp,"sun auz = %d\n", _iSunA);
        fprintf(fp,"sun elv = %d\n", _iSunE);
        fprintf(fp,"moon auz = %d\n", _iMoonA);
        fprintf(fp,"moon elv = %d\n", _iMoonE);
        fprintf(fp,"air temperature = %d\n", _iTemperature);
        fprintf(fp,"air humidity = %d\n", _iHumidity);
        fprintf(fp,"air pressure = %d\n", _iPressure);
        fprintf(fp,"wind speed = %d\n", _iWindSpeed);
        fprintf(fp,"wind dir = %d\n", _iWindDirection);
        fprintf(fp,"ground visibility = %d\n", _iGroundVisibility);
        fprintf(fp,"cloud rate = %d\n", _iCloudage);
        fprintf(fp,"dewpoint temp = %d\n", _iDewPointTemp);
        fprintf(fp,"vis one min = %d\n", _iVisibilityOneMinute);
        fprintf(fp,"vis ten min = %d\n", _iVisibilityTenMinute);
        fprintf(fp,"rain fall = %d\n", _iRainfall);
        fprintf(fp,"subtype = %d\n",_subType);
        fprintf(fp,"HCX = %d\n",_HCX);
        fprintf(fp,"HCY = %d\n",_HCY);
        fprintf(fp,"LCX = %d\n",_LCX);
        fprintf(fp,"LCY = %d\n",_LCY);
        fprintf(fp,"_HRad = %f\n",_HRad);
        fprintf(fp,"_LRad = %f\n",_LRad);
        fprintf(fp,"_HIndex = %f\n",_HIndex);
        fprintf(fp,"_LIndex = %f\n",_LIndex);


        fprintf(fp, "target info = {\n");
        i=0;
        if(_tarNum==1)
        {
            fprintf(fp, "[%d,%d,%d,%d,%d]\n",_tarinfo[i].iRcTarX,_tarinfo[i].iRcTarY,_tarinfo[i].iRcTarW,_tarinfo[i].iRcTarH,_tarinfo[i].iDistance);
        }
        else
        {
            for(i=0;i<_tarNum-1;i++)
            {
                fprintf(fp, "[%d,%d,%d,%d,%d],",_tarinfo[i].iRcTarX,_tarinfo[i].iRcTarY,_tarinfo[i].iRcTarW,_tarinfo[i].iRcTarH,_tarinfo[i].iDistance);
            }
            if(i>0)
            {
                fprintf(fp, "[%d,%d,%d,%d,%d]\n",_tarinfo[i].iRcTarX,_tarinfo[i].iRcTarY,_tarinfo[i].iRcTarW,_tarinfo[i].iRcTarH,_tarinfo[i].iDistance);
            }
        }
 
        fprintf(fp,"}");
        fprintf(fp,"\n");
        
        fclose(fp);
    }
};
class ENVIImg
{
public:
	ENVIImg()
	{
		m_data=NULL;
	}
	~ENVIImg()
	{
		if(NULL==m_data)
		{
			free(m_data);
		}
	}
    void clear()
    {
        if(NULL==m_data)
        {
            free(m_data);
        }
    }
    void Subset(int x,int y,int w,int h,std::string ofn)
    {
        EX_ENVIMETA meta=m_meta;
        meta._samples=w;
        meta._lines=h;
        std::string hdr=ofn.substr(0,ofn.find_last_of("."))+".hdr";
        FILE* fp;
        char* buf=NULL;
        ///单波段
        buf=new char[w*h*m_itemsize];
        for(int i=0;i<h;i++)
        {
            memcpy(buf+i*w*m_itemsize,(char*)m_data+((y+i)*m_meta._samples+x)*m_itemsize,w*m_itemsize);
        }
        fp=fopen(ofn.c_str(),"wb");
        fwrite(buf,m_itemsize,w*h,fp);
        fclose(fp);
        meta.output(hdr);
        delete buf;
        buf=NULL;

    }
	template <typename T>
    void ExportENVIFile(T* vmData,EX_ENVIMETA eh,string fn)
    {
		FILE* fp;
		long i, j, k;
		fp = fopen(fn.c_str(), "wb");
		if (fp == NULL)
		{
			printf("open %s to write wrong!\n",fn.c_str());
		}
		long w, h, b;
		w = eh._samples;
		h = eh._lines;
		b = eh._bands;
		fwrite(vmData, sizeof(T), h*w*b, fp);
		fclose(fp);
		std::string s1;
		s1 = fn.substr(0, fn.find_last_of(".")) + ".hdr";
        eh.output(s1);
    }
	template <typename T>
    void ExportENVIFile(T* vmData,ENVIMETA eh,string fn)
    {
		FILE* fp;
		long i, j, k;
		fp = fopen(fn.c_str(), "wb");
		if (fp == NULL)
		{
			printf("open %s to write wrong!\n",fn.c_str());
		}
		long w, h, b;
		w = eh._samples;
		h = eh._lines;
		b = eh._bands;
		fwrite(vmData, sizeof(T), h*w*b, fp);
		fclose(fp);
		std::string s1;
		s1 = fn.substr(0, fn.find_last_of(".")) + ".hdr";
        eh.output(s1);
    }

    void LoadMeta(std::string fn,std::string ext=".img")
    {
        std::string imgfn;
        imgfn=fn.substr(0,fn.rfind('.'));
        imgfn+=ext;
        m_meta.load(fn);
        FILE* fp=fopen(imgfn.c_str(),"rb");
		switch(m_meta._datatype){
		case 1:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(char));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(char), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=1;
			break;
		case 2:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned short));
            fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned short), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=2;
			break;
		case 3:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned long));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned long), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=4;
			break;
		case 4:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(float));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(float), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=4;
			break;
		case 5:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(double));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(double), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=8;
			break;
		case  12:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned short));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned short ), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=2;
			break;
		case 13:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned long));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned long ), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=4;
			break;
		default:
			//cout<<"not support"<<endl;
			break;
		}
    }
	void LoadRaw(std::string fn)
	{
        //qDebug()<<"loadraw.............."<<fn.c_str();
        std::string hdr;
        hdr=fn.substr(0,fn.rfind('.'));
        hdr+=".hdr";
        //qDebug()<<"loadhdr........................."<<hdr.c_str();
        m_meta.load(hdr);
        //qDebug()<<"load hdr OK";

		m_lines = m_meta._lines;
		m_samples = m_meta._samples;
		m_bands = m_meta._bands;
        //qDebug()<<"lines:"<<m_lines<<"samples:"<<m_samples<<"bands:"<<m_bands;
        //m_meta.output();
		FILE* fp=NULL;
		switch(m_meta._datatype){
		case 1:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(char));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(char), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=1;
			break;
		case 2:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned short));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned short), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=2;
			break;
		case 3:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned long));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned long), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=4;
			break;
		case 4:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(float));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(float), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=4;
			break;
		case 5:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(double));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(double), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=8;
			break;
		case  12:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned short));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned short ), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=2;
			break;
		case 13:
            if(NULL==m_data)
			    m_data=malloc(m_lines*m_samples*m_bands*sizeof(unsigned long));
			fp = fopen(fn.c_str(), "rb");
			fread(m_data, sizeof(unsigned long ), m_lines*m_samples*m_bands, fp);
			fclose(fp);
            m_itemsize=4;
			break;
		default:
			//cout<<"not support"<<endl;
			break;
		}
		
	}
	long rows()
	{
		return m_lines;//行数
	}
	long cols()
	{
		return m_samples;//列数
	}
	long bands()
	{
		return m_bands;
	}
	std::string RootName()
	{
		return m_RootName;
	}
	long dataType()
	{
		return m_dataType;
	}
	void* data()
	{
        return m_data;
	}
	long InterLeave()
	{
		return m_InterLeave;
	}
	std::vector < float >* WaveLength()
	{
		return &m_vWv;

	}
	std::vector < float >* FWHM()
	{
		return &m_vFWHM;
	}
    int it()
    {
        return m_meta._it;
    }
    void setIT(int it)
    {
        m_meta._it=it;
    }

    float KT()
    {
        return m_meta._BBKT;
    }
    void setKT(float kt)
    {
        m_meta._BBKT=kt;
    }

    float emis()
    {
        return m_meta._emissity;
    }
    void setEmis(float ems)
    {
        m_meta._emissity=ems;
    }

    int gain()
    {
        return m_meta._gain;
    }
    void setGain(int gain)
    {
        m_meta._gain=gain;
    }

    void setDataType(int dt)
    {
        m_dataType=dt;
        m_meta._datatype=dt;
    }
    float middlewl()
    {
        return m_meta._middlewl;
    }
    EX_ENVIMETA& meta()
    {
        return m_meta;
    }
private:
	std::string m_RootName;
	long m_lines;
	long m_samples;
	long m_bands;
	long m_dataType;	//1:Byte 2: signed short 3: signed long 4:float 5:double 
	//6:2x32 comp 9: 2x64 comp 12: ushort 13:ulong 14 signed longlong 15 ulonglong
	long m_InterLeave;	//0:BIP 1:BIL 2:BSQ
	std::vector < float > m_vWv;
	std::vector < float > m_vFWHM;
	void *m_data;
    EX_ENVIMETA m_meta;
    int m_itemsize=2; //
};
#if defined(_WIN32) || defined(_WIN64) || defined(WINDOWS)
#pragma pack(pop)
#else
#pragma pack()
#endif
#endif
