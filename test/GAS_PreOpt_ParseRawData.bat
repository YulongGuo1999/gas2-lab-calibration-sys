@echo off
set ITYPE=0
set DIR_FLAG=2290_335mA
set SUBBG=0
rem Radiocalib data process
set IPROT=1

set BAND_ID=1
set RAW_LIST=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%_Data.lst
set EXTRACT_BAND=-1
set OUTPUT_ILS_ROOT=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%
if not exist %OUTPUT_ILS_ROOT% mkdir %OUTPUT_ILS_ROOT%
@echo Extract Band %BAND_ID% data...........
GAS_PreOpt %ITYPE% %RAW_LIST% %BAND_ID% %EXTRACT_BAND% %OUTPUT_ILS_ROOT% %SUBBG% %IPROT%


set BAND_ID=2
set RAW_LIST=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%_Data.lst
set EXTRACT_BAND=-1
set OUTPUT_ILS_ROOT=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%
if not exist %OUTPUT_ILS_ROOT% mkdir %OUTPUT_ILS_ROOT%
@echo Extract Band %BAND_ID% data...........
GAS_PreOpt %ITYPE% %RAW_LIST% %BAND_ID% %EXTRACT_BAND% %OUTPUT_ILS_ROOT%  %SUBBG% %IPROT%

set BAND_ID=3
set RAW_LIST=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%_Data.lst
set EXTRACT_BAND=-1
set OUTPUT_ILS_ROOT=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%
if not exist %OUTPUT_ILS_ROOT% mkdir %OUTPUT_ILS_ROOT%
@echo Extract Band %BAND_ID% data...........
GAS_PreOpt %ITYPE% %RAW_LIST% %BAND_ID% %EXTRACT_BAND% %OUTPUT_ILS_ROOT%  %SUBBG% %IPROT%

set BAND_ID=4
set RAW_LIST=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%_Data.lst
set EXTRACT_BAND=-1
set OUTPUT_ILS_ROOT=E:\GAS_PROJ\Test_Data\RAD\B%BAND_ID%
if not exist %OUTPUT_ILS_ROOT% mkdir %OUTPUT_ILS_ROOT%
@echo Extract Band %BAND_ID% data...........
GAS_PreOpt %ITYPE% %RAW_LIST% %BAND_ID% %EXTRACT_BAND% %OUTPUT_ILS_ROOT%  %SUBBG% %IPROT%
