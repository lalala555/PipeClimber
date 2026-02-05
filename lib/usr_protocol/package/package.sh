#!/bin/bash

DstDir='./usr_protocol'
Host=$1
Configuration=$2

rm -rf $DstDir
mkdir -p $DstDir

WorkingDir=`pwd`
echo $WorkingDir

#copy sh
cp -f ../src/usr_protocol.h $DstDir

#copy program
scp root@$Host:/install/product/$Configuration/usr_protocol/$Configuration/usr_protocol.so $DstDir

#tar
#cd $DstDir
CurrDate=`date +"%Y%m%d"`
#tar -zcf uns_$CurrDate.tar.gz kill_uns.sh partition.sh start_uns.sh UnsWatchdog UnsServer  factorySetting
tar -zcf usr_protocol_$CurrDate.tar.gz usr_protocol

#mv uns_$CurrDate.tar.gz ./../
#./tar_uns.sh