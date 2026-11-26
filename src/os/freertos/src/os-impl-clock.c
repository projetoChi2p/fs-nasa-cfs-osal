/*
 *  NASA Docket No. GSC-18,370-1, and identified as "Operating System Abstraction Layer"
 *
 *
 *  Copyright (c) 2024 Universidade Federal do Rio Grande do Sul
 *
 *
 *  Copyright (c) 2021 Patrick Paul
 *  SPDX-License-Identifier: MIT-0
 *
 *
 *  Copyright (c) 2019 United States Government as represented by
 *  the Administrator of the National Aeronautics and Space Administration.
 *  All Rights Reserved.
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/**
 * \file     os-impl-time.c
 * \ingroup  freertos
 * \author   joseph.p.hickey@nasa.gov
 * \author   Patrick Paul
 * \author   Fabio Benevenuti
 */


#include <string.h>
#include <unistd.h>
#include <sys/types.h>


#include "common_types.h"
#include "osapi.h"
//#include "osapi-os-core.h"
//#include "osapi-os-filesys.h"
#include "os-shared-filesys.h"
#include "os-shared-idmap.h"
#include "os-shared-globaldefs.h"

#include "os-freertos.h"



/****************************************************************************************
                                   Data Types
****************************************************************************************/


/****************************************************************************************
                                   GLOBAL DATA
 ***************************************************************************************/


/****************************************************************************************
                         IMPLEMENTATION-SPECIFIC ROUTINES
             These are specific to this particular operating system
 ****************************************************************************************/

/****************************************************************************************
                                Clock API
 ***************************************************************************************/

int32 OS_GetLocalTime_Impl(OS_time_t *time_struct)
{


    /* @TODO use uniformly the clocks
     * - Some clocks use HLP_*() functions, usually fed by FreeRTOS timer callback
     * - Some clocks use xTaskGetTickCount() directly
     * - Some boards may support hardware RTC, which, differently from FreeRTOS tick,
     *   increase while interrupts disabled.
     *
     */
    /* ATTENTION: We are using FreeRTOS tick count as wall clock,
     * but it is not strictly correct because it does not increment
     * inside critical sections.
     */
    TickType_t current_ticks;
    int64 current_microsecs;
    OS_time_t current_time;

    current_ticks = xTaskGetTickCount();
    current_ticks -= FreeRTOS_GlobalVars.localtime_epoch_freertos;

    current_microsecs = ( current_ticks * ((int64)1000*1000 )) / configTICK_RATE_HZ;

    current_time = OS_TimeFromTotalMicroseconds(current_microsecs);

    *time_struct = OS_TimeAdd(current_time, FreeRTOS_GlobalVars.localtime_epoch_osal);

    return OS_SUCCESS;
}


int32 OS_SetLocalTime_Impl(const OS_time_t *time_struct)
{

    /* ATTENTION: We are using FreeRTOS tick count as wall clock,
     * but it is not strictly correct because it does not increment
     * inside critical sections.
     */
    FreeRTOS_GlobalVars.localtime_epoch_freertos = xTaskGetTickCount();
    FreeRTOS_GlobalVars.localtime_epoch_osal = *time_struct;

    return OS_SUCCESS;
}


/*----------------------------------------------------------------
 *
 * Function: OS_GetMonotonicTime_Impl
 *
 *  Purpose: Implemented per internal OSAL API
 *           See prototype for argument/return detail
 *
 *  Time since the scheduler started, from the FreeRTOS tick count.
 *  The tick counter wraps (after ~49.7 days with a 32-bit tick at 1 kHz),
 *  so the kernel's tick-overflow counter is added on top. Both are read
 *  together, inside a critical section, by vTaskSetTimeOutState().
 *  Not callable from an ISR.
 *
 *-----------------------------------------------------------------*/
int32 OS_GetMonotonicTime_Impl(OS_time_t *time_struct)
{
    TimeOut_t now;
    uint64    ticks_per_overflow;
    uint64    total_ticks;

    vTaskSetTimeOutState(&now);

    ticks_per_overflow = (uint64)portMAX_DELAY + 1;

    total_ticks = ((uint64)(UBaseType_t)now.xOverflowCount * ticks_per_overflow) + (uint64)now.xTimeOnEntering;

    *time_struct = OS_TimeAssembleFromMicroseconds((int64)(total_ticks / configTICK_RATE_HZ),
                                                   (uint32)(((total_ticks % configTICK_RATE_HZ) * 1000000) / configTICK_RATE_HZ));

    return OS_SUCCESS;
}
