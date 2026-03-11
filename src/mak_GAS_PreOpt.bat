@echo off
if "%VS170COMNTOOLS%" == "" ( 
        call d:\vc.bat 
)

set MCPP=GAS_PreOpt.cpp
set EXE=GAS_PreOpt.exe
cl  %MCPP% -D "WIN32" -D "GSL_DLL" gsl.lib gslcblas.lib

