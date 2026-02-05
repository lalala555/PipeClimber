#copy include file
rm spider_sdk -rf
INCLUDE_DIR="./spider_sdk/include"
BIN_DIR="./spider_sdk/bin_x86"
LIB_DIR="./spider_sdk/lib_x86"
DOXYGEN_DIR="./include_doxygen"

mkdir -p $INCLUDE_DIR
mkdir -p $BIN_DIR
mkdir -p $LIB_DIR

#记录日志
LOG_FILE="./spider_sdk/git_hash.log"

echo "lib" > $LOG_FILE
git rev-parse HEAD >> $LOG_FILE

cp -f ../../uns_common/command/UsrDomain.h $INCLUDE_DIR
cp -f ../../uns_common/include/UsrCommonConst.h $INCLUDE_DIR
cp -f ../../uns_common/include/USRError.h $INCLUDE_DIR
#cp -f ../lib/uns_sdk_dll/src/UnsMediaSdk.h $INCLUDE_DIR
#cp -f ../lib/uns_sdk_dll/src/UnsSystemSdk.h $INCLUDE_DIR
#cp -f ../lib/uns_sdk_dll/src/UsrMediaSdk.h $INCLUDE_DIR
#cp -f ../lib/uns_sdk_dll/src/UsrSystemSdk.h $INCLUDE_DIR
cp -f ../src/SpiderMedia.h $INCLUDE_DIR


#cp -f ../lib/uns_common/include/UsrCommonConst.h $DOXYGEN_DIR
#cp -f ../lib/uns_sdk_dll/src/UsrMediaSdk.h $DOXYGEN_DIR
#cp -f ../lib/uns_sdk_dll/src/UsrSystemSdk.h $DOXYGEN_DIR

cp -f ../../../win32_bin/usr_sdk.lib $LIB_DIR
cp -f ../../../win32_bin/usr_sdk.dll $BIN_DIR
cp -f ../../../win32_bin/pipe_record.exe $BIN_DIR

cp -f ../common_bin_x86/*.dll $BIN_DIR
cp -f ../../third_lib/ffmpeg/bin_win32/avcodec-*.dll $BIN_DIR
cp -f ../../third_lib/ffmpeg/bin_win32/avformat-*.dll $BIN_DIR
cp -f ../../third_lib/ffmpeg/bin_win32/avfilter-*.dll $BIN_DIR
cp -f ../../third_lib/ffmpeg/bin_win32/avutil-*.dll $BIN_DIR
cp -f ../../third_lib/ffmpeg/bin_win32/swresample-*.dll $BIN_DIR
cp -f ../../third_lib/ffmpeg/bin_win32/swscale-*.dll $BIN_DIR
cp -f ../../third_lib/ffmpeg/bin_win32/postproc-*.dll $BIN_DIR
cp -f ../../third_lib/sdl2-2.0.10/lib/x86/SDL2.dll $BIN_DIR
cp -f ../../third_lib/iconv/win32/libiconv.dll $BIN_DIR
cp -f ../../third_lib/log4cplus/lib_win32/log4cplusD.dll $BIN_DIR
cp -f ../../pipe_record/src/RecordConfig.xml $BIN_DIR

cp /d/OpenSSL-Win32/bin/libeay32.dll $BIN_DIR
cp /d/OpenSSL-Win32/bin/ssleay32.dll $BIN_DIR

#tar -zcf usr_sdk.tar.gz usr_sdk
CurrDate=`date +"%Y%m%d"`
tar -zcf spider_sdk_$CurrDate.tar.gz spider_sdk