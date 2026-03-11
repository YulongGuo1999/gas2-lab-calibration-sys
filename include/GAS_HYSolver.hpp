#ifndef _GAS_HY_SOLVER_HPP_
#define _GAS_HY_SOLVER_HPP_
#include <gsl/gsl_vector.h>
#include <gsl/gsl_matrix.h>
#include <gsl/gsl_blas.h>
#include <gsl/gsl_multifit_nlinear.h>
#include <gsl/gsl_rng.h>
#include <gsl/gsl_randist.h>
#include <gsl/gsl_sf_gamma.h>
typedef int (* FDF_FUN) (const gsl_vector * x, void * params, gsl_vector * f);
typedef int (* FDF_JAC) (const gsl_vector * x, void * params, gsl_matrix * df);
typedef int (* FDF_HESS) (const gsl_vector * x, const gsl_vector * v, void * params, gsl_vector * fvv);
void super_gauss(std::vector<double> x,int P,double X0,double W,std::vector<double>& y)
{
    int i=0;
    double r=0.0;
    if(y.empty())
    {
        y=std::vector<double>(x.size(),0.0);
        y.reserve(x.size());
    }
    for( double ix:x)
    {
        r=(ix-X0);

        y[i]=exp(-pow((r/W),2*P));
        i++;
    }
}
void flat_gauss(std::vector<double> x,int N,double X0,double W,std::vector<double>& y)
{
    int i=0;
    if(y.empty())
    {
        y=std::vector<double>(x.size(),0.0);
    }
    for( double ix:x)
    {
        double tv=0.0;
        double kv;
        for(int n=0;n<N;n++)
        {
            double nfac = gsl_sf_fact(n);
            double pw = gsl_pow_int((ix - X0) * sqrt(N)/W, 2 * n);
            tv+=pw/gsl_sf_fact(n);
        }
        kv=(ix-X0)/W;
        double ek = exp(-N * kv * kv);
        y[i]=ek*tv;
        i++;
    }
}

int super_gauss_cost(const gsl_vector* para,void* obsdata,gsl_vector* cost)
{
    OBSDATA* pobs=(OBSDATA*)obsdata;
    size_t n=pobs->n;
    double* x=pobs->t;
    double* y=pobs->y;
    
    double X0=gsl_vector_get(para,0);
    double W=gsl_vector_get(para,1);
    double P=SG_P;
    double Yfit;
    double rv;
    std::vector<double> vy(n,0.0);
    std::vector<double> vx(n,0.0);
    int i;
    for(i=0;i<n;i++)
    {
        vx[i]=x[i];
    }
    super_gauss(vx,P,X0,W,vy);
    for(i=0;i<n;i++)
    {
        gsl_vector_set(cost,i,vy[i]-y[i]);
    }
    return GSL_SUCCESS;
}
int flat_gauss_cost(const gsl_vector* para,void* obsdata,gsl_vector* cost)
{
    OBSDATA* pobs=(OBSDATA*)obsdata;
    size_t n=pobs->n;
    double* x=pobs->t;
    double* y=pobs->y;
    
    double X0=gsl_vector_get(para,0);
    double W=gsl_vector_get(para,1);
    double N=20;
    double Yfit;
    double rv;
    std::vector<double> vy(n,0.0);
    std::vector<double> vx(n,0.0);
    int i;
    for(i=0;i<n;i++)
    {
        vx[i]=x[i];
    }
    flat_gauss(vx,N,X0,W,vy);
    for(i=0;i<n;i++)
    {
        gsl_vector_set(cost,i,vy[i]-y[i]);
    }
    return GSL_SUCCESS;
}


std::vector<double> SG_Power_Rate(double fwhm,double nom_fwhm)
{
    const long N=1000;
    const long ir=8;

    std::vector<double> x(N);
    std::vector<double> y;
    std::vector<double> rate;
    x.reserve(N);
    double stride=(2*ir*fwhm+1)/1000.0;
    strided_iota(x.begin(),x.end(),(-ir)*fwhm,stride);
    super_gauss(x,SG_P,0.0,fwhm,y);
    double s3,s2,s1,s0;
    s3=s2=s1=0.0;
    s0=0.0;
    for(int i=0;i<x.size();i++)
    {
        if(fabs(x[i])<nom_fwhm)
        {
            s1+=y[i];
        }
        if(fabs(x[i])<2*nom_fwhm)
        {
            s2+=y[i];
        }
        if(fabs(x[i])<3*nom_fwhm)
        {
            s3+=y[i];
        }

        s0+=y[i];
    }
    if(s0>0)
    {
        rate.push_back(s1/s0);
        rate.push_back(s2/s0);
        rate.push_back(s3/s0);
    }
    else
    {
        rate.push_back(HY_UNVALID_VALUE);
        rate.push_back(HY_UNVALID_VALUE);
        rate.push_back(HY_UNVALID_VALUE);
    }
    return rate;
}
class HYSolver
{
public:
    HYSolver();
    ~HYSolver();
    template <class T>
    void init(std::vector<double> p,std::vector<T> xobs,std::vector<T> yobs);
    double solve(FDF_FUN fun,FDF_JAC jac,FDF_HESS hess);
    std::vector<double> p();
private:

    const gsl_rng_type* m_rng_T;
    gsl_multifit_nlinear_fdf m_fdf;
    gsl_multifit_nlinear_parameters m_fdf_params;
    gsl_multifit_nlinear_workspace* m_work;
    OBSDATA m_fitdata;
    gsl_rng* m_r;
    gsl_vector* m_x;
    size_t m_p;

    size_t m_max_iter;
    double m_xtol;
    double m_gtol;
    double m_ftol;
    bool m_bInit;
    static void callback(const size_t iter, void* params, const gsl_multifit_nlinear_workspace* w);
    
    
};
HYSolver::HYSolver()
{
    m_rng_T=gsl_rng_default;
    m_fdf_params=gsl_multifit_nlinear_default_parameters();

    gsl_rng_env_setup();
    m_r=gsl_rng_alloc(m_rng_T);
    m_x=NULL;
    m_p=2;
    
    m_max_iter=50;
    m_xtol=1.0e-8;
    m_gtol=1.0e-8;
    m_ftol=1.0e-8;
    m_bInit=false;

    m_fitdata.t = NULL;
    m_fitdata.y = NULL;
    m_work=NULL;

}
HYSolver::~HYSolver()
{
    if(NULL!=m_x)
    {
        gsl_vector_free(m_x);
        m_x=NULL;
    }
    gsl_rng_free(m_r);
    if (NULL != m_fitdata.t)
    {
        delete m_fitdata.t;
        m_fitdata.t = NULL;
    }
    if (NULL != m_fitdata.y)
    {
        delete m_fitdata.y;
        m_fitdata.y = NULL;
    }
    if(NULL!=m_work)
    {
        gsl_multifit_nlinear_free(m_work);
    }
}
template <class T>
void HYSolver::init(std::vector<double> p,std::vector<T> xobs,std::vector<T> yobs)
{
    int i;
    m_p=p.size();
    m_x=gsl_vector_alloc(m_p);

    for(i=0;i<m_p;i++)
    {
        gsl_vector_set(m_x,i,p[i]);
    }
    if(NULL==m_fitdata.t)
    {
        m_fitdata.n=xobs.size();
        m_fitdata.t = new double[m_fitdata.n];
        m_fitdata.y = new double[m_fitdata.n];
    }
    for(i=0;i< m_fitdata.n;i++ )
    {
        m_fitdata.t[i] = xobs[i];
        m_fitdata.y[i] = yobs[i];
    }
    
    m_fdf.n=m_fitdata.n;
    m_fdf.p=m_p;
    m_fdf.params=&m_fitdata;

    m_fdf.df=NULL;
    m_fdf.fvv=NULL;
    //m_fdf_params.trs=gsl_multifit_nlinear_trs_lmaccel;
    m_fdf_params.trs=gsl_multifit_nlinear_trs_lm;
    m_bInit=true;


}
/*
@brief 
@requirement init must be called before ;
@param fun custom objective /cost function  
@return cost value
*/
double  HYSolver::solve(FDF_FUN fun,FDF_JAC jac=NULL,FDF_HESS hess=NULL)
{
    if(!m_bInit)
    {
        fprintf(stdout,"init must be called before solve\n");
        return HY_UNVALID_VALUE;
    }
    
    int info;
    double chisq0, chisq, rcond;
 
    
    const gsl_multifit_nlinear_type *T = gsl_multifit_nlinear_trust;
    m_fdf.f=fun;
    m_fdf.df=jac;
    m_fdf.fvv=hess;

    size_t n= m_fdf.n;
    size_t p= m_fdf.p;


 
    m_work=gsl_multifit_nlinear_alloc(T,&m_fdf_params,n,p);

    gsl_vector * f = gsl_multifit_nlinear_residual(m_work);
    gsl_vector * y = gsl_multifit_nlinear_position(m_work);
    
    gsl_multifit_nlinear_init(m_x,&m_fdf,m_work);

    gsl_blas_ddot(f,f,&chisq0);

    gsl_multifit_nlinear_driver(m_max_iter,m_xtol,m_gtol,m_ftol,NULL,NULL,&info,m_work);
    //gsl_multifit_nlinear_driver(m_max_iter, m_xtol, m_gtol, m_ftol, HYSolver::callback, NULL, &info, m_work);
    
    gsl_blas_ddot(f,f,&chisq);
    gsl_multifit_nlinear_rcond(&rcond,m_work);
    
    /*
    fprintf(stderr, "NITER         = %zu\n", gsl_multifit_nlinear_niter(m_work));
    fprintf(stderr, "NFEV          = %zu\n", m_fdf.nevalf);
    fprintf(stderr, "NJEV          = %zu\n", m_fdf.nevaldf);
    fprintf(stderr, "NAEV          = %zu\n", m_fdf.nevalfvv);
    fprintf(stderr, "initial cost  = %.12e\n", chisq0);
    fprintf(stderr, "final cost    = %.12e\n", chisq);
    fprintf(stderr, "final x       = (N:%d, X0:%.12e, W:%.12e)\n", 20,gsl_vector_get(y, 0), gsl_vector_get(y, 1));
    fprintf(stderr, "final cond(J) = %.12e\n", 1.0 / rcond);
    */
    return chisq;
}
std::vector<double> HYSolver::p()
{
    std::vector<double> para(m_p,0.0);
    gsl_vector* f = gsl_multifit_nlinear_residual(m_work);
    gsl_vector* x = gsl_multifit_nlinear_position(m_work);
    for(int i=0;i<m_p;i++)
    {
        para[i]=gsl_vector_get(x,i);
    }
    return para;
}

void HYSolver::callback(const size_t iter, void* params,
    const gsl_multifit_nlinear_workspace* w)
{
    //printf("iter:%d enter\n",iter);
    gsl_vector* f = gsl_multifit_nlinear_residual(w);
    gsl_vector* x = gsl_multifit_nlinear_position(w);
    double avratio = gsl_multifit_nlinear_avratio(w);
    double rcond;

    (void)params; /* not used */

    /* compute reciprocal condition number of J(x) */
    gsl_multifit_nlinear_rcond(&rcond, w);

    fprintf(stderr, "iter %2zu: N = %d, X0 = %.4f, W = %.4f, |a|/|v| = %.4f cond(J) = %8.4f, |f(x)| = %.4f\n",
        iter,
        20,
        gsl_vector_get(x, 0),
        gsl_vector_get(x, 1),
        avratio,
        1.0 / rcond,
        gsl_blas_dnrm2(f));
}

#endif;
