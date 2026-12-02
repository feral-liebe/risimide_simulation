#include "halo.h"
 
 #define GPIO_DIR 0x100C0000
 #define RED_LED 0x10080004
 #define YELLOW_LED 0x10080008
 #define GREEN_LED 0x10080010
 
 void delay(void)
 {
     delay_us(500);
 }
 
 int fw_main(void)
 {
     WRITE_REGISTER(GPIO_DIR, 0x07);
 
     while (1)
     {
         WRITE_REGISTER(RED_LED, 1);
         WRITE_REGISTER(YELLOW_LED, 0);
         WRITE_REGISTER(GREEN_LED, 0);
         delay();
 
         WRITE_REGISTER(RED_LED, 0);
         WRITE_REGISTER(YELLOW_LED, 1);
         WRITE_REGISTER(GREEN_LED, 0);
         delay();
 
         WRITE_REGISTER(RED_LED, 0);
         WRITE_REGISTER(YELLOW_LED, 0);
         WRITE_REGISTER(GREEN_LED, 1);
         delay();
     }
 
     return 0;
 }