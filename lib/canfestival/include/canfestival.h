/**
 ***********************************************************************************************************************
 * @file   CANFESTIVAL.H
 * @author ZhangRan
 * @date   2019/10/29
 * @brief
 *
 * <h2><center>&copy; COPYRIGHT 2020 SCHRODER CORPORATION</center></h2>
 *
 ***********************************************************************************************************************
 */

#ifndef __USR_CANFESTIVAL_H
#define __USR_CANFESTIVAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "data.h"
#include "timerscfg.h"

/**
 * @brief Send a CAN message
 * @param port CanFestival file descriptor
 * @param *m The CAN message to send
 * @return 0 if succes
 */
UNS8 canSend(CAN_PORT port, Message *m);

#ifdef __cplusplus
};
#endif

#endif /*UNIX_H_*/
