@echo off
set ITYPE=0
set DIR_FLAG=2290_335mA
set RAW_LIST=E:\GAS2_cal\GAS2_cal_data\with_power\B4\TYPE\%DIR_FLAG%\%DIR_FLAG%_laser\gas_b4_list.lst
set BAND_ID=4
set EXTRACT_BAND=-1
set OUTPUT_ILS_ROOT=E:\GAS2_cal\GAS2_cal_data\with_power\B4\TYPE\%DIR_FLAG%\%DIR_FLAG%_out_1

GAS_PreOpt %ITYPE% %RAW_LIST% %BAND_ID% %EXTRACT_BAND% %OUTPUT_ILS_ROOT%

set ITYPE=1
set FIT_RESULT_ROOT=E:\GAS2_cal\GAS2_cal_data\with_power\B4\TYPE\%DIR_FLAG%\%DIR_FLAG%_out_1
set FIT_FLAG=%DIR_FLAG%_first
GAS_PreOpt %ITYPE% %OUTPUT_ILS_ROOT% %BAND_ID% %FIT_RESULT_ROOT% %FIT_FLAG%
