#!/bin/bash

CurrDate=`date +"%Y%m%d"`
tar -zcf usr_s2e_proxy_$CurrDate.tar.gz kill_proxy.sh start_proxy.sh watchdog usr_s2e_proxy config
