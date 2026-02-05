#!/bin/bash

EXE=watchdog

killall -15 $EXE

#sleep 3

cd /usr/local/usr_s2e_proxy
chmod +x *.sh
chmod +x $EXE

./$EXE /usr/local/usr_s2e_proxy usr_s2e_proxy &

exit 0

