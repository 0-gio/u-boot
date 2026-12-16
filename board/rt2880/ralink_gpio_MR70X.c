#include <common.h>
#include "ralink_gpio_reg.h"
#include "ralink_gpio_MT7621.h"

typedef enum
{    
    GPIO_LED_INTERNET_GREEN = 3,
    GPIO_LED_INTERNET_ORANGE = 4,     
    GPIO_BUTTON_WIFI_RESET = 19,
    GPIO_BUTTON_RESET = 8
}
GPIO_NAME_t;


void ralink_gpio_init(void)
{
    u32 gpiomode;
	
	gpiomode = le32_to_cpu(*(volatile u32 *)(RALINK_REG_GPIOMODE));
	/* set gpio mode */
    /*
     * GPIO10: CTS2_N
     * GPIO18: WDT_RST_N
     * GPIO16: JTCLK
     * GPIO15: JTMS
     * GPIO13: JTDO
     * GPIO14: JTDI
     * GPIO09: RTS2_N
     * GPIO05: RTS3_N
     * GPIO0:  GPIO0
     * GPIO11: TXD2
     * GPIO04: I2C_SCLK 
     * GPIO03: I2C_SD
     * GPIO7:  TXD3
     * GPIO8:  RXD3
     */
     	/* overwrite UART3_MODE UART2_MODE JTAG_MODE WDT_MODE I2C_MODE */
    gpiomode &= ~((3*RALINK_GPIOMODE_WDT) |  (3*RALINK_GPIOMODE_UART2) 
                | (3*RALINK_GPIOMODE_UART3) | (1*RALINK_GPIOMODE_JTAG) | (1*RALINK_GPIOMODE_I2C));

	gpiomode |= (1*RALINK_GPIOMODE_WDT) | (1*RALINK_GPIOMODE_UART2) 
				| (1*RALINK_GPIOMODE_UART3) | (1*RALINK_GPIOMODE_JTAG) | (1*RALINK_GPIOMODE_I2C);
	*(volatile u32 *)(RALINK_REG_GPIOMODE) = cpu_to_le32(gpiomode);


	/*only turn on led_power, turn off all others*/
	 set_gpio_dir(GPIO_LED_INTERNET_GREEN, DIR_INPUT);
	 //set_gpio_data(GPIO_LED_INTERNET_GREEN, OUTPUT_LOW);
	  
	 set_gpio_dir(GPIO_LED_INTERNET_ORANGE, DIR_OUTPUT);
	 set_gpio_data(GPIO_LED_INTERNET_ORANGE, OUTPUT_HIGH); 
		 
	 set_gpio_dir(GPIO_BUTTON_WIFI_RESET, DIR_OUTPUT);
	 set_gpio_data(GPIO_BUTTON_WIFI_RESET, OUTPUT_HIGH);

	 set_gpio_dir(GPIO_BUTTON_RESET, DIR_INPUT);
    
}

void all_led_check(int step)
{
	if(0 == step)
    {
    	    // do nothing as the value is set in init!
	    //all_led_on();
	}

	else if(1 == step)
	{
	   mdelay(500); /*let green on for 500ms*/
	   
	    /* led internet should change another color */
	    /* turn on GPIO_LED_INTERNET_ORANGE */
		set_gpio_dir(GPIO_LED_INTERNET_GREEN, DIR_OUTPUT);
	    set_gpio_data(GPIO_LED_INTERNET_ORANGE, OUTPUT_LOW);
	     
	    /* turn off GPIO_LED_INTERNET_GREEN */
	    set_gpio_data(GPIO_LED_INTERNET_GREEN, OUTPUT_HIGH);
	}
	//mdelay(1000);

	else if(2 == step)
	{
	   /* all led off but power led on */		
	   all_led_on();	     	     
	}
}

void all_led_on()
{
     /*turn orange off first*/		
	set_gpio_dir(GPIO_LED_INTERNET_GREEN, DIR_OUTPUT);
    set_gpio_data(GPIO_LED_INTERNET_ORANGE, OUTPUT_LOW);     
    set_gpio_data(GPIO_LED_INTERNET_GREEN, OUTPUT_HIGH);      
}

/* this function is called when uboot end */
void all_led_off()
{
    /* set all led off but power led on*/   
    set_gpio_data(GPIO_LED_INTERNET_ORANGE, OUTPUT_HIGH);     
    set_gpio_data(GPIO_LED_INTERNET_GREEN, OUTPUT_HIGH);     
}

/* called by firmware recovery checking */
int is_recovery_button_pressed()
{
	u32 data;
	get_gpio_data(GPIO_BUTTON_RESET, &data);
	if (data == 0)
		return 1;

	return 0;
}

