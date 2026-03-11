#ifndef _GAS_RAD_DB_HPP_
#define _GAS_RAD_DB_HPP_
#include <vector>
#include <string>
#include <map>
#include <gsl/gsl_math.h>
#include <gsl/gsl_spline.h>
#define SKIP_ROW_BY_NAME(buf,name) \
        if(strstr(buf,name)!=NULL) \
        { \
            continue; \
        } 

#define SR6500_CHANNELS 2151
class GAS_RadDB
{
public:
    GAS_RadDB();
    ~GAS_RadDB();
    void load(std::string lstfn);
    std::vector<double> specrad(int inx,std::vector<double> x); 
    int levels();
private:
    std::vector<std::vector<double>> m_SpecRad;
    std::vector<int> m_Level;
    std::vector<double> m_Wavelength;
        
};


GAS_RadDB::GAS_RadDB()
{
}
GAS_RadDB::~GAS_RadDB()
{
}
int GAS_RadDB::levels()
{
    return m_Level.size();
}
void GAS_RadDB::load(std::string lstfn)
{
    FILE* fplst=NULL;
    char lstbuf[1024];
    int iLev=0;
    bool bWaveLength=false;
    fplst = fopen(lstfn.c_str(), "r");
    while(NULL!=fgets(lstbuf,1024,fplst))
    {
        if ('#' == lstbuf[0])
            continue;
        int lev=0;
        char fn[512];
	    FILE* fp=NULL;
	    char buf[512];
	    double wl,ref,rad;
        int ich=0;

        sscanf(lstbuf,"%d\t%s",&lev,fn);
        m_Level.push_back(lev);
        m_SpecRad.push_back(std::vector<double>(SR6500_CHANNELS,0.0));

        if(strstr(fn,"\n")!=0)
        {
            fn[strlen(fn)]='\0';
        }
	    fp=fopen(fn,"r");
	    while(NULL!=fgets(buf,512,fp))
	    {
	        SKIP_ROW_BY_NAME(buf,"Comment");
	        SKIP_ROW_BY_NAME(buf,"Version");
	        SKIP_ROW_BY_NAME(buf,"File Name");
	        SKIP_ROW_BY_NAME(buf,"Instrument");
	        SKIP_ROW_BY_NAME(buf,"Detectors");
	        SKIP_ROW_BY_NAME(buf,"Measurement");
	        SKIP_ROW_BY_NAME(buf,"Date");
	        SKIP_ROW_BY_NAME(buf,"Time");
	        SKIP_ROW_BY_NAME(buf,"Temperature");
	        SKIP_ROW_BY_NAME(buf,"TEC Silicon Temperature");
	        SKIP_ROW_BY_NAME(buf,"Battery Voltage");
	        SKIP_ROW_BY_NAME(buf,"Averages");
	        SKIP_ROW_BY_NAME(buf,"Integration");
	        SKIP_ROW_BY_NAME(buf,"Dark Mode");
	        SKIP_ROW_BY_NAME(buf,"Foreoptic");
	        SKIP_ROW_BY_NAME(buf,"Radiometric Calibration");
	        SKIP_ROW_BY_NAME(buf,"Units");
	        SKIP_ROW_BY_NAME(buf,"Wavelength Range");
	        SKIP_ROW_BY_NAME(buf,"Latitude");
	        SKIP_ROW_BY_NAME(buf,"Longitude");
	        SKIP_ROW_BY_NAME(buf,"Altitude");
	        SKIP_ROW_BY_NAME(buf,"GPS Time");
	        SKIP_ROW_BY_NAME(buf,"Satellites");
	        SKIP_ROW_BY_NAME(buf,"Calibrated Reference Correction File");
	        SKIP_ROW_BY_NAME(buf,"Channels");
	        SKIP_ROW_BY_NAME(buf,"Columns");
	        SKIP_ROW_BY_NAME(buf,"Data:");
	        SKIP_ROW_BY_NAME(buf,"Wvl");
	        sscanf(buf,"%lf\t%lf\t%lf",&wl,&ref,&rad);
            if(!bWaveLength)
            {
                m_Wavelength.push_back(wl);
            }
            m_SpecRad[iLev][ich]=rad;
            
	        ich++;
	    }
	    
	    if(NULL!=fp)
	    {
	        fclose(fp);
	        fp=NULL;
	    }
	    iLev++;
        bWaveLength=true;
    }//end of while
    if(NULL!=fplst)
    {
        fclose(fplst);
        fplst=NULL;
    }
}
std::vector<double> GAS_RadDB::specrad(int inx,std::vector<double> x)
{
    const size_t N=m_Wavelength.size();
    std::vector<double> y(std::vector<double>(x.size(),0.0));
    gsl_interp_accel *acc = gsl_interp_accel_alloc();
    gsl_spline *spline_cubic = gsl_spline_alloc(gsl_interp_cspline, N);
    //gsl_spline *spline_akima = gsl_spline_alloc(gsl_interp_akima, N);
    //gsl_spline *spline_steffen = gsl_spline_alloc(gsl_interp_steffen, N);
    
    gsl_spline_init(spline_cubic, m_Wavelength.data(), m_SpecRad[inx].data(), N);
//    gsl_spline_init(spline_akima, m_Wavelength.data(), m_SpecRad[inx].data(), N);
//    gsl_spline_init(spline_steffen, m_Wavelength.data(), m_SpecRad[inx].data(),N);
    for(int i=0;i<x.size();i++)
    {
        y[i]=gsl_spline_eval(spline_cubic,x[i], acc);
		//printf("gsl_spline_eval>>%d,%lf\n", i, y[i]);
    } 

    gsl_spline_free(spline_cubic);
    //gsl_spline_free(spline_akima);
    //gsl_spline_free(spline_steffen);
    gsl_interp_accel_free(acc);
    return y;
}
#endif
