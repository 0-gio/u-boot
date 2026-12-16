/*  Copyright(c) 2009-2013 Shenzhen TP-LINK Technologies Co.Ltd.
 *
 * file		atheros_led.h
 * brief		
 * details	
 *
 * author	Wu Zhiqin
 * version	
 * date		23Apr13
 *
 * history 	\arg	
 */


#ifndef __ATHEROS_LED_H__
#define __ATHEROS_LED_H__

#include "atheros.h"

/**************************************************************************************************/
/*                                           DEFINES                                              */
/**************************************************************************************************/

/* Wu Zhiqin, 2013-10-31. LED changed, WLAN 2.4G and 5G share one LED, 4 LAN port share one LED,
 * 2 USB port share one LED
 */
#if 0 
#define TP_GPIO_WIFI2GLED	12
#define TP_GPIO_WIFI5GLED	17

#define TP_GPIO_WPSLED		15
#define TP_GPIO_USBLED1		18
#define TP_GPIO_USBLED2		23
#else
#define TP_GPIO_WIFILED		12
#define TP_GPIO_WPSLED		15

#define TP_GPIO_USBLED		18
#define TP_GPIO_LANLED		23
#endif


#define TP_GPIO_6318RESET	19

// #define GPIO_OUT_FUNCTION2_ADDRESS	0x18040034 	/* defined in 955x.h */
#define TP_GPIO_6318RESET_FUNC	24


/**************************************************************************************************/
/*                                           TYPES                                                */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           VARIABLES                                            */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           FUNCTIONS                                            */
/**************************************************************************************************/

#endif	/* __ATHEROS_LED_H__ */

