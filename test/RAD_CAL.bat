@echo off
set ITYPE=3
set SED_DATA_LISTFILE=D:\GAS_PROJ\GAS_PROJ\SpectralEvolution\SpectralEvolution\sr_list.lst.B1.lst
set WAVELENGTH_FILE=D:\GAS_PROJ\GAS_PROJ\RC_testData\wl\754_mA_coef.wl
set DN_MEAN_FILE=D:\GAS_PROJ\GAS_PROJ\Test_Data\RAD\rad_cal\B1\mean\B1_mean.lst.B1.lst
set N_ORDER=3
set RC_COEF_FILE=D:\GAS_PROJ\GAS_PROJ\Test_Data\RAD\rad_cal\B1\mean\RC_coef0.csv

@echo Extract ITYPE %ITYPE% data...........

GAS_PreOpt %ITYPE% %SED_DATA_LISTFILE% %WAVELENGTH_FILE% %DN_MEAN_FILE% %N_ORDER% %RC_COEF_FILE%



@echo off;set ITYPE=3;set SED_DATA_LISTFILE=D:\GAS_PROJ\GAS_PROJ\SpectralEvolution\SpectralEvolution\sr_list.lst.B1.lst;set WAVELENGTH_FILE=D:\GAS_PROJ\GAS_PROJ\RC_testData\wl\754_mA_coef.wl;set DN_MEAN_FILE=D:\GAS_PROJ\GAS_PROJ\Test_Data\RAD\rad_cal\B1\mean\B1_mean.lst.B1.lst;set N_ORDER=3;set RC_COEF_FILE=D:\GAS_PROJ\GAS_PROJ\Test_Data\RAD\rad_cal\B1\mean\RC_coef0.csv;@echo Extract ITYPE %ITYPE% data...........;GAS_PreOpt %ITYPE% %SED_DATA_LISTFILE% %WAVELENGTH_FILE% %DN_MEAN_FILE% %N_ORDER% %RC_COEF_FILE%

3 D:\GAS_PROJ\GAS_PROJ\SpectralEvolution\SpectralEvolution\sr_list.lst.B1.lst D:\GAS_PROJ\GAS_PROJ\RC_testData\wl\754_mA_coef.wl D:\GAS_PROJ\GAS_PROJ\Test_Data\RAD\rad_cal\B1\mean\B1_mean.lst.B1.lst 3 D:\GAS_PROJ\GAS_PROJ\Test_Data\RAD\rad_cal\B1\mean\RC_coef0.csv