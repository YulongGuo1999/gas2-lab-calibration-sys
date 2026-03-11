#ifndef _GAS_RAD_CALIB_DATASET_HPP_
#define _GAS_RAD_CALIB_DATASET_HPP_

#include <string>
#include <vector>
#include <map>

#include "GAS_Util.hpp"

class GAS_RadCalib_DS
{
public:
    GAS_RadCalib_DS();
    ~GAS_RadCalib_DS();
    void loadDN(std::string dslstfn);
    void loadWL(std::string wcfroot);
    std::vector<double>& wavelength(int pix);
    std::vector<double>& MeanDN(int pix,int ch);
    int levels();
    int channels();
    int pixels();
private:
    std::vector<std::string> m_dsfn;
    std::vector<int> m_Level;
    //std::vector<std::vector<float>> m_DNMean;
    std::vector<std::vector<std::vector<double>>> m_DNMean;
    std::vector<std::vector<double>> m_wavelength;
    int m_bandid;
};

GAS_RadCalib_DS::GAS_RadCalib_DS()
{
}
GAS_RadCalib_DS::~GAS_RadCalib_DS()
{
}
int GAS_RadCalib_DS::levels()
{
    return m_Level.size();
}
int GAS_RadCalib_DS::channels()
{
    return m_wavelength[0].size();
}
int GAS_RadCalib_DS::pixels()
{
    return m_wavelength.size();
}
std::vector<double>& GAS_RadCalib_DS::MeanDN(int pix,int ch)
{
    return m_DNMean[pix][ch];
}
std::vector<double>& GAS_RadCalib_DS::wavelength(int pix)
{
    return m_wavelength[pix-1];
}
void GAS_RadCalib_DS::loadDN(std::string dslstfn)
{
    FILE* fp=NULL;
    char buf[512];
    char dnfn[512];
    float lev;
    float* pMean=NULL;
    int i;
    fp=fopen(dslstfn.c_str(),"r");
    i=0;


    while(NULL!=fgets(buf,512,fp))
    {
		printf("%s\n", buf);
        if('#'!=buf[0])
        {
            sscanf(buf,"%f\t%s",&lev,dnfn);
            m_Level.push_back(lev);
            m_dsfn.push_back(dnfn);

            ENVIMETA envi;
            envi.load(dnfn);
            ///use linear memory,2-d memory in the future
            ///envi.lines is sample and envi.samples is channels
            
            if(NULL==pMean)
            {
                pMean=new float[envi._samples*envi._lines];
            }
            FILE* fp1=NULL;
            fp1=fopen(dnfn,"rb");
            fread(pMean,sizeof(float),envi._samples*envi._lines,fp1);
            //pixel
            for(int j=0;j<envi._lines;j++)
            {
                //channels
                for(int k=0;k<envi._samples;k++)
                {
                    //m_DNMean[j][k][i]=pMean[j*envi._samples+k];
					m_DNMean[j][k].push_back(pMean[j*envi._samples + k]);
                }
            }
            if(NULL!=fp1)
            {
                fclose(fp1);
                //delete(fp1);
				fp1 = NULL;
            }
            i++;

        }
        else
        {
            char* token=NULL;
            if(strstr(buf,"#BAND:")!=NULL)
            {
                token=strtok(buf,":");
                token=strtok(NULL,":");
                sscanf(token,"B%d",&m_bandid);
                if(m_bandid==1)
                {
                    m_DNMean=std::vector<std::vector<std::vector<double>>>(RAW_MODE_SAMPLES_B1,std::vector<std::vector<double>>(B1_CHANNEL_SIZE,std::vector<double>()));
                }
                if(m_bandid==2)
                {
                    m_DNMean=std::vector<std::vector<std::vector<double>>>(RAW_MODE_SAMPLES_B2,std::vector<std::vector<double>>(B2_CHANNEL_SIZE,std::vector<double>()));
                }
                if(m_bandid==3)
                {
                    m_DNMean=std::vector<std::vector<std::vector<double>>>(RAW_MODE_SAMPLES_B3,std::vector<std::vector<double>>(B3_CHANNEL_SIZE,std::vector<double>()));
                }
                if(m_bandid==4)
                {
                    m_DNMean=std::vector<std::vector<std::vector<double>>>(RAW_MODE_SAMPLES_B4,std::vector<std::vector<double>>(B4_CHANNEL_SIZE,std::vector<double>()));
                }
            }
        }
    }

    if(NULL!=fp)
    {
        fclose(fp);
        fp=NULL;
    }
}
/**
 * @brief WL file is a table file datasets of wcf .wl
 */
void GAS_RadCalib_DS::loadWL(std::string wlfn)
{
 
    char colbuf[512];
    HY_Tbl tbl(wlfn);
    tbl.load();
	//for (int i = 0; i < tbl.cols(); i++)
	//for (int i = 0; i < tbl.cols() - 1; i++)
 //   {
 //       sprintf(colbuf,"Ch_%d",i+1);
 //       m_wavelength.push_back(tbl[colbuf]);
 //   }

	for (int i = 0; i < tbl.rows(); i++)
	{
		m_wavelength.push_back(std::vector<double>());
		for (int j = 0; j < tbl.cols()-1; j++)
		{
			sprintf(colbuf, "Ch_%d", j + 1);
			m_wavelength[i].push_back(tbl[colbuf][i]);
		}
	}
}

#endif
