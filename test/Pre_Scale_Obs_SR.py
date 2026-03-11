import pandas as pds
import os
import argparse
def findBegWith(d,bfn):
    for root,dirs,files in os.walk(d):
        for f in files:
            if f.startswith(bfn) and f.endswith('mean.spec'):
                return os.path.join(root,f)
    return "no_file"
def Band(Obs_Dir,Sr_Dir,frm):
    B1=[]
    B2=[]
    B3=[]
    B4=[]
    for it,obs_flag in frm.iterrows():
        
        obs_flag['观测文件绝对路径']=findBegWith(Obs_Dir,obs_flag['谱段+能级'])
        
        obs_flag['SR文件绝对路径']=os.path.join(Sr_Dir,obs_flag['子目录'],obs_flag['辐射计起始文件名'])+'.sed'
        if('B1_' in obs_flag['谱段+能级']):
            obs_flag['波段']='B1'
            B1.append(obs_flag)
        if('B2_' in obs_flag['谱段+能级']):
            obs_flag['波段']='B1'
            B2.append(obs_flag)
        if('B3_' in obs_flag['谱段+能级']):
            obs_flag['波段']='B1'
            B3.append(obs_flag)
        if('B4_' in obs_flag['谱段+能级']):
            obs_flag['波段']='B1'
            B4.append(obs_flag)
    return B1,B2,B3,B4
def OutBandList(Band,Obslst,Srlst):
    fObs=open(Obslst,"w")
    fSr=open(Srlst,"w")
    fObs.write("#Level\tDN_Mean_File\n#Attention Level must be subset of SR6500_Levels.lst\n#BAND:%s\n"%(Band[0]['波段']))   
    fSr.write("#Level\tSED\n")
    for i,v in enumerate(Band):
        fObs.write("%d\t%s\n"%(i,v['观测文件绝对路径']+"_mean.spec"))
        fSr.write("%d\t%s\n"%(i,v['SR文件绝对路径']))
        
    
    fObs.close()
    fSr.close()
    
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('-or','--obsrecord',dest='obsrec',help='Obs data\'s record file,which include raw data and SR file' ,required=True)
    parser.add_argument('-od','--obsdir',dest='obsdir',help='Obs Data\'s storage path',required=True)
    parser.add_argument('-sd','--srdir',dest='srdir',help='sr Data\'s storage path',required=True)
    parser.add_argument('-olf','--obslevellistflag',dest='obslist',help='Obs data\'s files flag arrange with leves' ,required=True)
    parser.add_argument('-slf','--srlevellistflag',dest='srlist',help='SR 6500 collects data flag,which level matchs data observed by camera' ,required=True)
    args=parser.parse_args()

    frm=pds.read_csv(args.obsrec,sep='\s+')
    
    B1,B2,B3,B4=Band(args.obsdir,args.srdir,frm)
    OutBandList(B1,args.obslist+'.B1.lst',args.srlist+'.B1.lst')
    OutBandList(B2,args.obslist+'.B2.lst',args.srlist+'.B2.lst')
    OutBandList(B3,args.obslist+'.B3.lst',args.srlist+'.B3.lst')
    OutBandList(B4,args.obslist+'.B4.lst',args.srlist+'.B4.lst')
    


