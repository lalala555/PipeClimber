QTDIR="D:/Qt/Qt5.14.2/5.14.2/msvc2017"
WIN32_BIN="./win32_bin_d"
Dbg="d"

rm -rf $WIN32_BIN/
mkdir -p $WIN32_BIN/plugins/platforms
mkdir -p $WIN32_BIN/plugins/imageformats

cp ./index.css $WIN32_BIN
cp ../../win32_bin/usr_report.dll $WIN32_BIN
cp -rf $QTDIR/bin/Qt5Core$Dbg.dll $WIN32_BIN
cp -rf $QTDIR/bin/Qt5PrintSupport$Dbg.dll $WIN32_BIN
cp -rf $QTDIR/bin/Qt5Gui$Dbg.dll $WIN32_BIN
cp -rf $QTDIR/bin/Qt5Widgets$Dbg.dll $WIN32_BIN
cp -rf $QTDIR/plugins/platforms/qwindows$Dbg.dll $WIN32_BIN/plugins/platforms
cp -rf $QTDIR/plugins/imageformats/qjpeg$Dbg.dll $WIN32_BIN/plugins/imageformats

echo "issue end, auto close"
for((t=3;t>0;t--))
do
    echo -ne "\b$t"
    sleep 1
done