#ifndef _GAS_WCF_DB_HPP_
#define _GAS_WCF_DB_HPP_
#include "GAS_Util.hpp"
typedef struct _WCF
{
    int _band;
    int _pix;
    float _x0;
    float _wg;
    float _fwhm;
    float _cov;
    float _pr1;
    float _pr2;
    float _pr3;
}WCF;
class GAS_WCFDB
{
public: 
    GAS_WCFDB();
    ~GAS_WCFDB();
    void load(std::string wcfroot,BAND_NAME bn,std::string flag);
    std::vector<std::vector<float>> wavelength(BAND_NAME bn);
    std::vector<std::vector<float>> fwhm(BAND_NAME bn);
    std::vector<std::vector<std::vector<float>>> pr(BAND_NAME bn);
private:
    std::vector<std::vector<WCF>> m_B1WL;
    std::vector<std::vector<WCF>> m_B2WL;
    std::vector<std::vector<WCF>> m_B3WL;
    std::vector<std::vector<WCF>> m_B4WL;
    std::map<BAND_NAME,std::vector<std::vector<WCF>>> m_WLMap;
};


GAS_WCFDB::GAS_WCFDB()
{
    m_WLMap={{B1,m_B1WL},{B2,m_B2WL},{B3,m_B3WL},{B4,m_B4WL}};
}
GAS_WCFDB::~GAS_WCFDB()
{
}
void GAS_WCFDB::load(std::string wcfroot,BAND_NAME band_id,std::string flag)
{
    
    std::vector<std::string> wcflst;
    WCF wo;
    //TraverseDirectory(wcfroot, wcflst,".wcf");
    char buf[512];
    char Band[8];
    int i,j;
    if(band_id==B1)
    {
        strcpy(Band,"B1");
        wo._band=1;
    }
    if(band_id==B2)
    {
        strcpy(Band,"B2");
        wo._band=2;
    }
    if(band_id==B3)
    {
        strcpy(Band,"B3");
        wo._band=3;
    }
    if(band_id==B4)
    {
        strcpy(Band,"B4");
        wo._band=4;
    }
    /**
     * @comment for sequential request by pix,TraverseDirectory is not used 
     */
    for(i=0;i<RAW_MODE_SAMPLES;i++)
    {
        sprintf(buf,"%s\\GAS_%s_pix%d_%s.wcf", wcfroot.c_str(),Band,i+1,flag.c_str());
        wcflst.push_back(buf);
    }

    j=0;
    for(auto wcf:wcflst)
    {
        printf("load WCF:%s ......\n", wcf.c_str());
	    HY_Tbl tbl(wcf);
        tbl.load();
        m_WLMap[band_id].push_back(std::vector<WCF>());
        for(i=0;i<tbl["X0"].size();i++)
        {
            //sscanf(wcf.c_str(),"GAS_%*s_pix%d",&(wo._pix),&(wo._ch));
            wo._pix=i;
            wo._x0=tbl["X0"][i];
            wo._wg=tbl["Wg"][i];     
            wo._fwhm=tbl["FWHM"][i];     
            wo._cov=tbl["CoefOfVar"][i];     
            wo._pr1=tbl["OneFWHM_PR"][i];
            wo._pr2=tbl["TwoFWHM_PR"][i];
            wo._pr3=tbl["ThreeFWHM_PR"][i];
            m_WLMap[band_id][j].push_back(wo);
        }
        j++; //pixel index
    }
}
std::vector<std::vector<float>> GAS_WCFDB::wavelength(BAND_NAME bn)
{
    std::vector<std::vector<float>> wl;
    int i=0;
    for(auto pix:m_WLMap[bn])
    {
        wl.push_back(std::vector<float>());
        for(auto wcf:pix)
        {
            wl[i].push_back(wcf._x0);
        }
        i++;
    }
    return wl;
}
std::vector<std::vector<float>> GAS_WCFDB::fwhm(BAND_NAME bn)
{
    std::vector<std::vector<float>> fwhm;
    int i=0;
    for(auto pix:m_WLMap[bn])
    {
        fwhm.push_back(std::vector<float>());
        for(auto wcf:pix)
        {
            fwhm[i].push_back(wcf._fwhm);
        }
        i++;
    }
    return fwhm;
}
std::vector<std::vector<std::vector<float>>> GAS_WCFDB::pr(BAND_NAME bn)
{
    std::vector<std::vector<std::vector<float>>> pr;
    int i=0;
    for(auto pix:m_WLMap[bn])
    {
        pr.push_back(std::vector<std::vector<float>>(3,std::vector<float>()));
        for(auto wcf:pix)
        {
            pr[i][0].push_back(wcf._pr1);
            pr[i][1].push_back(wcf._pr2);
            pr[i][2].push_back(wcf._pr3);
        }
        i++;
    }
    return pr;
}
#endif
