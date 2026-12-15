/*  Copyright(c) 2009-2013 Shenzhen TP-LINK Technologies Co.Ltd.
 *
 * file		atheros_led.c
 * brief		
 * details	
 *
 * author	Wu Zhiqin
 * version	
 * date		23Apr13
 *
 * history 	\arg	
 */

#include <common.h>
#include <asm/addrspace.h>
#include <asm/types.h>
#include "atheros_led.h"

/**************************************************************************************************/
/*                                           DEFINES                                              */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           TYPES                                                */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           EXTERN_PROTOTYPES                                    */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           LOCAL_PROTOTYPES                                     */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           VARIABLES                                            */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           LOCAL_FUNCTIONS                                      */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           PUBLIC_FUNCTIONS                                     */
/**************************************************************************************************/

/**************************************************************************************************/
/*                                           GLOBAL_FUNCTIONS                                     */
/**************************************************************************************************/

void led_init(void)
{
	ath_reg_rmw_set(GPIO_OUT_ADDRESS, (1 << TP_GPIO_6318RESET));
	ath_reg_rmw_clear(GPIO_OUT_FUNCTION2_ADDRESS, 0xf << TP_GPIO_6318RESET_FUNC);
	
/* Wu Zhiqin, 2013-10-31. LED changed, WLAN 2.4G and 5G share one LED, 4 LAN port share one LED,
 * 2 USB port share one LED
 */
#if 0 
	ath_reg_rmw_clear(GPIO_OE_ADDRESS, 
			(1 << TP_GPIO_WIFI2GLED)
			| (1 << TP_GPIO_WIFI5GLED)
			| (1 << TP_GPIO_WPSLED)
			| (1 << TP_GPIO_USBLED1)
			| (1 << TP_GPIO_USBLED2));

	ath_reg_rmw_clear(GPIO_OUT_ADDRESS, 
			(1 << TP_GPIO_WIFI2GLED)
			| (1 << TP_GPIO_WIFI5GLED)
			| (1 << TP_GPIO_WPSLED)
			| (1 << TP_GPIO_USBLED1)
			| (1 << TP_GPIO_USBLED2));

	udelay(1000000);	/* 灯亮的时间 */
	
	ath_reg_rmw_set(GPIO_OUT_ADDRESS, 
			(1 << TP_GPIO_WIFI2GLED)
			| (1 << TP_GPIO_WIFI5GLED)
			| (1 << TP_GPIO_WPSLED)
			| (1 << TP_GPIO_USBLED1)
			| (1 << TP_GPIO_USBLED2));
#else
	ath_reg_rmw_clear(GPIO_OE_ADDRESS, 
			(1 << TP_GPIO_WIFILED)
			| (1 << TP_GPIO_WPSLED)
			| (1 << TP_GPIO_USBLED)
			| (1 << TP_GPIO_LANLED));

	ath_reg_rmw_clear(GPIO_OUT_ADDRESS, 
			(1 << TP_GPIO_WIFILED)
			| (1 << TP_GPIO_WPSLED)
			| (1 << TP_GPIO_USBLED)
			| (1 << TP_GPIO_LANLED));

	udelay(1000000);	/* 灯亮的时间 */
	
	ath_reg_rmw_set(GPIO_OUT_ADDRESS, 
			(1 << TP_GPIO_WIFILED)
			| (1 << TP_GPIO_WPSLED)
			| (1 << TP_GPIO_USBLED)
			| (1 << TP_GPIO_LANLED));
#endif
}

