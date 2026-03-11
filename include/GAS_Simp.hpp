#ifndef _HY_GAS_SIMP_HPP_
#define _HY_GAS_SIMP_HPP_
#include <stdio.h>
#include <vector>
#include <string>
#include <map>
#include <set>
#include "GAS_Util.hpp"
class FY3GASPACK
{
public:
    FY3GASPACK()
    {
        Init();
    }

    ~FY3GASPACK()
    {
    }
    void exportTo(BAND_NAME bn)
    {
        ENVIMETA envi;
        char of[512];
        if(m_prot==0)
            sprintf(of,"%s\\%.4f-%.3fmw_%s-01.spec",m_datafile_root.c_str(),m_wavelength,m_power,m_tmflag.c_str()); 
        if(m_prot==1)
            sprintf(of,"%s\\B%d_%.4f_%s-02.spec",m_datafile_root.c_str(),m_RadBand,m_Rad,m_tmflag.c_str()); 

        FILE* fp=fopen(of,"wb");
        int i;
        for(i=0;i<m_map_DS[bn].size();i++)
        {
            //fwrite(m_map_DS[bn][i].data(),sizeof(uint16_t),m_map_sz[bn]*RAW_MODE_SAMPLES,fp);
            fwrite(m_map_DS[bn][i].data(),sizeof(uint16_t),m_map_sz[bn]*m_map_ModeSample[bn],fp);
        }
        fclose(fp);
        envi._wavlenunit="nm";
        envi._sensortype="FY08_GAS";
        envi._datatype=12; //uint16_t;
        envi._bandnames.push_back(m_map_name[bn]);
       
        envi._wavelength.push_back(m_wavelength);
        envi._fwhm.push_back(0.01);
        envi._samples=m_map_sz[bn];
        //envi._lines=RAW_MODE_SAMPLES;
        envi._lines=m_map_ModeSample[bn];
        envi._bands=m_map_DS[bn].size();

        if(m_prot==0)
            sprintf(of,"%s\\%.4f-%.3fmw_%s-01.hdr",m_datafile_root.c_str(),m_wavelength,m_power,m_tmflag.c_str()); 
        if(m_prot==1)
            sprintf(of,"%s\\B%d_%.4f_%s-02.hdr",m_datafile_root.c_str(),m_RadBand,m_Rad,m_tmflag.c_str()); 

        envi.output(of);
        if(m_prot==0)
            sprintf(of,"%s\\%.4f-%.3fmw_%s-01_mean.spec",m_datafile_root.c_str(),m_wavelength,m_power,m_tmflag.c_str()); 
        if(m_prot==1)
            sprintf(of,"%s\\B%d_%.4f_%s-02_mean.spec",m_datafile_root.c_str(),m_RadBand,m_Rad,m_tmflag.c_str()); 

        fp=fopen(of,"wb");
        //fwrite(m_map_Mean_Frm[bn].data(),sizeof(float),m_map_sz[bn]*RAW_MODE_SAMPLES,fp);
        fwrite(m_map_Mean_Frm[bn].data(),sizeof(float),m_map_sz[bn]*m_map_ModeSample[bn],fp);
        fclose(fp);
        if (m_prot == 0)
            sprintf(of,"%s\\%.4f-%.3fmw_%s-01_mean.hdr",m_datafile_root.c_str(),m_wavelength,m_power,m_tmflag.c_str()); 
        if (m_prot == 1)
            sprintf(of, "%s\\B%d_%.4f_%s-02_mean.hdr", m_datafile_root.c_str(), m_RadBand, m_Rad,m_tmflag.c_str());
        envi._datatype=4; //float;
        envi._bands=1;
        envi.output(of);
        
        if(m_prot==0)
            sprintf(of,"%s\\%.4f-%.3fmw_%s-01_diff.spec",m_datafile_root.c_str(),m_wavelength,m_power,m_tmflag.c_str()); 
        if(m_prot==1)
            sprintf(of,"%s\\B%d_%.4f_%s-02_diff.spec",m_datafile_root.c_str(),m_RadBand,m_Rad,m_tmflag.c_str()); 

        fp=fopen(of,"wb");
        for(i=0;i<m_map_DS[bn].size();i++)
        {
            //fwrite(m_map_Diff_Frm[bn][i].data(),sizeof(float),m_map_sz[bn]*RAW_MODE_SAMPLES,fp);
            fwrite(m_map_Diff_Frm[bn][i].data(),sizeof(float),m_map_sz[bn]*m_map_ModeSample[bn],fp);
        }
        fclose(fp);
        if(m_prot==0)
            sprintf(of,"%s\\%.4f-%.3fmw_%s-02_diff.hdr",m_datafile_root.c_str(),m_wavelength,m_power,m_tmflag.c_str()); 
        if(m_prot==1)
            sprintf(of,"%s\\B%d_%.4f_%s-02_diff.hdr",m_datafile_root.c_str(), m_RadBand,m_Rad,m_tmflag.c_str());
        envi._datatype=4; //float;
        envi._bands=m_map_DS[bn].size();
        envi.output(of);

    }
    uint32_t channels()
    {
        return m_channels;
    }
    uint32_t samples()
    {
        return m_samples;
    }
    void load(std::string fn,BAND_NAME bn,int iprot=0)
    {
        parse_fname(fn,iprot); 
        FILE* fp=fopen(fn.c_str(),"rb");
        //SIMP_HEADER header;
        GAS_PACK_HEADER_RAW header;
        FRAME_HEADER_RAW frameheader;
        uint16_t* pdata = m_map_Frm[bn].data();
        m_lines=0;
        m_channels=m_map_sz[bn];
        //m_samples=RAW_MODE_SAMPLES;
        m_samples=m_map_ModeSample[bn];
        ENG_PARAM param;
        while(NULL!=fread(&header,sizeof(header),1,fp))
        {
            long curp = ftell(fp);
            //read frame header
            param.parse(header._eng_param);
            pdata = m_map_Frm[bn].data();
            for (int j = 0; j < m_samples; j++)
            {
                
                fread(&frameheader, sizeof(frameheader), 1, fp);
                //fread(m_map_Frm[bn].data(),sizeof(uint16_t),m_map_sz[bn]*RAW_MODE_SAMPLES,fp);
                size_t sz = fread(pdata, sizeof(uint16_t), m_channels, fp);

                pdata += m_channels;
            }
            curp = ftell(fp);
            swap(m_map_Frm[bn]);
            m_map_DS[bn].push_back(m_map_Frm[bn]);
            //m_map_Diff_Frm[bn].push_back(std::vector<float>(m_map_sz[bn]*RAW_MODE_SAMPLES));
            m_map_Diff_Frm[bn].push_back(std::vector<float>(m_map_sz[bn]*m_map_ModeSample[bn]));
            m_lines++;
           
        }
        if (NULL!=fp)
        {
            fclose(fp);
            fp=NULL;
        }
    }
    uint32_t lines()
    {
        //printf("m_lines:%d\n",m_lines);
        return m_lines;
    }
    float wavelength()
    {
        return m_wavelength;
    }
    float power()
    {
        return m_power;
    }
    void Mean(BAND_NAME bn)
    {
        int i,j;
        for(i=0;i<m_map_DS[bn].size();i++)
        {
            for(j=0;j<m_map_Mean_Frm[bn].size();j++)
            {
                m_map_Mean_Frm[bn][j]+=m_map_DS[bn][i][j];
            }
        }
        for(j=0;j<m_map_Mean_Frm[bn].size();j++)
        {
            m_map_Mean_Frm[bn][j]/=m_map_DS[bn].size();
        }
    }
    void Diff(BAND_NAME bn)
    {
        int i,j;
        for(i=0;i<m_map_DS[bn].size();i++)
        {
            for(j=0;j<m_map_Mean_Frm[bn].size();j++)
            {
                m_map_Diff_Frm[bn][i][j]=m_map_Mean_Frm[bn][j]-m_map_DS[bn][i][j];
            }
        }

    }
    FPAXY argmax(BAND_NAME bn)
    {
        ///only one retrun ,extend it if needed
        return *m_map_index[bn].begin();
    } 
    FPAXY FindMax(BAND_NAME bn)
    {
        int i,j;
        uint16_t vmax=0;
        FPAXY inxmax;
        for(j=0;j<m_map_Mean_Frm[bn].size();j++)
        {
            if(m_map_Mean_Frm[bn][j]>vmax)
            {
                vmax=m_map_Mean_Frm[bn][j];
                inxmax._x=j;
                inxmax._v=vmax;
            }
        }
        
        inxmax._y=(int)(inxmax._x/m_map_sz[bn]);
        inxmax._x=inxmax._x%m_map_sz[bn];
        ///maybe loop added for all inxmax 
        m_map_index[bn].insert(inxmax);
        return inxmax;
    }
    std::vector<float>* Centroid(BAND_NAME bn)
    {
        int i,j;
        double w,vw;
        int l,r;
        if(m_map_index[bn].empty())
        {
            m_argmax=FindMax(bn);
        }
        l=m_argmax._x-HALF_SLIT_WIN<0?0:m_argmax._x-HALF_SLIT_WIN;
        r=m_argmax._x+HALF_SLIT_WIN >m_map_sz[bn] ? m_map_sz[bn]:m_argmax._x+HALF_SLIT_WIN;
        //for(i=0;i<RAW_MODE_SAMPLES;i++)
        for(i=0;i<m_map_ModeSample[bn];i++)
        {
            w=0.0;
            vw=0.0;
            ///Mean_Frm use one vector for matrix,with loop m_map_sz[bn];
	        for(j=l;j<=r;j++)
	        {
	            vw+=(m_map_Mean_Frm[bn][i*m_map_sz[bn]+j]*j);
	            w+=m_map_Mean_Frm[bn][i*m_map_sz[bn]+j];
	        }
            m_map_Centroid[bn][i]=vw/w;
        }
        return &m_map_Centroid[bn];
    }
    void setPowerNorm()
    {
        m_bPowerNorm=true;
    }
    void MeanSubBG(BAND_NAME bn,std::vector<float> bg)
    {
        for(int i=0;i<m_map_Mean_Frm[bn].size();i++)
        {
            m_map_Mean_Frm[bn][i]-=bg[i];
            if(m_bPowerNorm)
            {
                m_map_Mean_Frm[bn][i]/=m_power;
            }
        }
    }
    std::vector<float>* MeanFrame(BAND_NAME bn)
    {
        return &m_map_Mean_Frm[bn];
    }
    void Init()
    {
        m_B1_Frm=std::vector<uint16_t>(B1_CHANNEL_SIZE*RAW_MODE_SAMPLES_B1);
        m_B2_Frm=std::vector<uint16_t>(B2_CHANNEL_SIZE*RAW_MODE_SAMPLES_B2);
        m_B3_Frm=std::vector<uint16_t>(B3_CHANNEL_SIZE*RAW_MODE_SAMPLES_B3);
        m_B4_Frm=std::vector<uint16_t>(B4_CHANNEL_SIZE*RAW_MODE_SAMPLES_B4);
        m_B1_Centroid=std::vector<float>(RAW_MODE_SAMPLES_B1);
        m_B2_Centroid=std::vector<float>(RAW_MODE_SAMPLES_B2);
        m_B3_Centroid=std::vector<float>(RAW_MODE_SAMPLES_B3);
        m_B4_Centroid=std::vector<float>(RAW_MODE_SAMPLES_B4);
        m_Mean_B1_Frm=std::vector<float>(B1_CHANNEL_SIZE*RAW_MODE_SAMPLES_B1,0.0);
        m_Mean_B2_Frm=std::vector<float>(B2_CHANNEL_SIZE*RAW_MODE_SAMPLES_B2,0.0);
        m_Mean_B3_Frm=std::vector<float>(B3_CHANNEL_SIZE*RAW_MODE_SAMPLES_B3,0.0);
        m_Mean_B4_Frm=std::vector<float>(B4_CHANNEL_SIZE*RAW_MODE_SAMPLES_B4,0.0);
        m_map_Frm={{B1,m_B1_Frm},{B2,m_B2_Frm},{B3,m_B3_Frm},{B4,m_B4_Frm}};  
        m_map_Mean_Frm={{B1,m_Mean_B1_Frm},{B2,m_Mean_B2_Frm},{B3,m_Mean_B3_Frm},{B4,m_Mean_B4_Frm}};  
        m_map_sz={{B1,B1_CHANNEL_SIZE},{B2,B2_CHANNEL_SIZE},{B3,B3_CHANNEL_SIZE},{B4,B4_CHANNEL_SIZE}};
        m_map_DS={{B1,B1_DS},{B2,B2_DS},{B3,B3_DS},{B4,B4_DS}};
        m_map_name={{B1,"B1"},{B2,"B2"},{B3,"B3"},{B4,"B4"}};
        m_map_index={{B1,m_B1_Inx},{B2,m_B2_Inx},{B3,m_B3_Inx},{B4,m_B4_Inx}};
        m_map_Centroid={{B1,m_B1_Centroid},{B2,m_B2_Centroid},{B3,m_B3_Centroid},{B4,m_B4_Centroid}};
        m_map_ModeSample={{B1,RAW_MODE_SAMPLES_B1},{B2,RAW_MODE_SAMPLES_B2},{B3,RAW_MODE_SAMPLES_B3},{B4,RAW_MODE_SAMPLES_B4}};
        m_bPowerNorm=false;
    }
private:
    std::vector<uint16_t> m_B1_Frm;
    std::vector<uint16_t> m_B2_Frm;
    std::vector<uint16_t> m_B3_Frm;
    std::vector<uint16_t> m_B4_Frm;
    std::vector<std::vector<float>> m_Diff_B1_Frm;
    std::vector<std::vector<float>> m_Diff_B2_Frm;
    std::vector<std::vector<float>> m_Diff_B3_Frm;
    std::vector<std::vector<float>> m_Diff_B4_Frm;
    std::vector<float> m_Mean_B1_Frm;
    std::vector<float> m_Mean_B2_Frm;
    std::vector<float> m_Mean_B3_Frm;
    std::vector<float> m_Mean_B4_Frm;
    std::vector<std::vector< uint16_t >> B1_DS;
    std::vector<std::vector< uint16_t >> B2_DS;
    std::vector<std::vector< uint16_t >> B3_DS;
    std::vector<std::vector< uint16_t >> B4_DS;
    std::set<FPAXY,FPAXYSortCriter> m_B1_Inx;
    std::set<FPAXY,FPAXYSortCriter> m_B2_Inx;
    std::set<FPAXY,FPAXYSortCriter> m_B3_Inx;
    std::set<FPAXY,FPAXYSortCriter> m_B4_Inx;
    std::vector<float> m_B1_Centroid;
    std::vector<float> m_B2_Centroid;
    std::vector<float> m_B3_Centroid;
    std::vector<float> m_B4_Centroid;

    std::map<BAND_NAME,std::vector<uint16_t>> m_map_Frm;
    std::map<BAND_NAME,std::vector<float>> m_map_Mean_Frm;
    std::map<BAND_NAME,std::vector< std::vector<float>>> m_map_Diff_Frm;
    std::map<BAND_NAME,CHANELS_SZ> m_map_sz;
    std::map<BAND_NAME,std::string> m_map_name;
    std::map<BAND_NAME,std::set<FPAXY,FPAXYSortCriter>> m_map_index;
    std::map<BAND_NAME,std::vector<std::vector<uint16_t>>> m_map_DS;
    std::map<BAND_NAME,std::vector<float>> m_map_Centroid;
    std::map<BAND_NAME,MODE_SAMPLES> m_map_ModeSample;
    uint32_t m_lines; ///数据帧数
    float m_wavelength;
    float m_power;
    std::string m_tmflag;
    std::string m_datafile_root;
    uint32_t m_channels;
    uint32_t m_samples;
    FPAXY m_argmax;
    bool m_bPowerNorm;
    ///辐射定标数据扩展
    int m_prot;//命名协议
    float m_Rad;//辐射定标数据名第二项
    int m_RadBand;  ///辐射定标波段标识

    
private:
    void swap(std::vector<uint16_t>& v1)
    {
        int i;
        for (i = 0; i < v1.size(); i++)
        {
            uint16_t h, l;
            h = (v1[i] << 8) ;
            l = (v1[i] >> 8);
            v1[i] = ((v1[i] << 8) & 0xFF00) + ((v1[i] >> 8) & 0x00FF);
        }
    }
    /**
     * @brief 需要根据命名规则重写
     * @param iprot协议类型：0:第一次光谱定标命名协议（中文29字符开始）,1：辐射定标类型（B***开始）
     */
    void parse_fname(std::string fni,int iprot=0)
    {
        std::string fn;
        int pos=fni.rfind("\/");

        if(-1==pos)
        {
            pos=fni.rfind("\\");
        }
        if(pos==-1)
        ///单文件
        {
            fn=fni;
            m_datafile_root=".\/";
        }
        else
        ///带路径
        {
            fn=fni.substr(pos+1);
            m_datafile_root=fni.substr(0,pos);
        }
        m_prot=iprot;
        if(iprot==0)
        {
	        if (fni.find("back") != -1 ||
	            fni.find("BACK") !=-1)
	        {
	            
	            m_wavelength = 0.0;
	            m_power = 0.0;
	            m_tmflag = fn.substr(5, 14);
	        }
	        else
	        { 
	            //m_wavelength=atof(fn.substr(0,6).c_str());
	            //m_power=atof(fn.substr(7,1).c_str());
	            //m_tmflag=fn.substr(11,14);
	            m_tmflag="20240201135331";
	            int year,mon,day,hour,min,sec,ms,bn;
	            char* p1 = (char*)(fn.c_str());
	            char tmbuf[128];
	            //sscanf(fn.c_str(),"%f-%fmw_%14s-00.dat",&m_wavelength,&m_power,m_tmflag.data());
	            sscanf(p1+29,"%f_%d-%d-%d-%d-%d-%d-%d_B%d",
	                    &m_wavelength,&year,&mon,&day,&hour,&min,&sec,&ms,&bn);
	            sprintf(tmbuf, "%4d%02d%02d%02d%02d%02d", year, mon, day, hour, min, sec);
	            m_tmflag = tmbuf;
	            ///填充mw值
	            m_power=8;
	        }
        }
        if(iprot==1)
        {
            if (fni.find("dark") != -1 ||
	            fni.find("DARK") !=-1)
	        {
	            
             
                int year,mon,day,hour,min,sec,ms,bn;
                char tmbuf[128];
	            m_wavelength = 0.0;
	            m_power = 0.0;
                std::vector<std::string> vs=s_split(fn,"_");
                //B4_DARK_type_2024-02-22-18-50-28-651_B4全.dat
                sscanf(vs[0].c_str(),"B%d",&m_RadBand);
                sscanf(vs[3].c_str(),"%d-%d-%d-%d-%d-%d-%d",
	                    &year,&mon,&day,&hour,&min,&sec,&ms);
                sprintf(tmbuf, "%4d%02d%02d%02d%02d%02d", year, mon, day, hour, min, sec);
	            m_tmflag = tmbuf;
	         
                m_Rad=0.0;
                
	        }
            else
            //B4_4.545_2024-02-22-16-31-41-140_B4全.dat
            {
                int year,mon,day,hour,min,sec,ms,bn;
                char tmbuf[128];
	            m_wavelength = 0.0;
	            m_power = 0.0;
                sscanf(fn.c_str(),"B%d_%f_%d-%d-%d-%d-%d-%d-%d_%*s",
                        &m_RadBand,&m_Rad,&year,&mon,&day,&hour,&min,&sec,&ms);
                sprintf(tmbuf, "%4d%02d%02d%02d%02d%02d", year, mon, day, hour, min, sec);
	            m_tmflag = tmbuf;
            }
        }
        
    }
};
#endif
