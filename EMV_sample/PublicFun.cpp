/*
 * Copyright(c) Castles Technology Co,. Ltd
 * 
 * File Name: PublicFun.cpp
 * Author: Gray Hu
 * Create Date: 2023-6-15
 * 
 * Description: Some public functions.
 */


#include "PublicFun.h"


/*
 * APGetSysTime:
 * Function: Get current time.
 * 
 * @param
 *      none
 * 
 * @return
 *      the current time(ms).
 * 
 * @Author: Gray 2023-6-12
 */
ULL APGetSysTime()//ms
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}