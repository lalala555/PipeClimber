#!/bin/bash

EXE=watchdog

killall -15 $EXE
#killall -15 UnsWebServer
killall -15 usr_s2e_proxy

#sleep 1s

check_cnt=0

while true; do
    ps_out=`ps -ef | grep usr_s2e_proxy | grep -v 'grep'`
    #echo ps_out=$ps_out
    result=$(echo $ps_out | grep "usr_s2e_proxy")
    if [[ "$result" != "" ]];then
        #echo $result
        #echo "Running"
        sleep 1s
    else
        #echo "Not Running"
        break
    fi
    let check_cnt++
    if [ $check_cnt -ge 10 ];then
        #echo check_cnt=$check_cnt
        let check_cnt=1
        pid=`echo $result | awk '{print $2}'`
        echo pid=$pid
        kill -9 $pid
    fi
done

echo "usr_s2e_proxy quit!"
exit 0
