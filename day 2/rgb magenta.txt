#include "halo.h"
 
 /* RGB LED Control Macros */
 #define RGB_R_ON() WRITE_REGISTER(0x10180400, 1)
 #define RGB_R_OFF() WRITE_REGISTER(0x10180400, 0)
 
 #define RGB_G_ON() WRITE_REGISTER(0x10180100, 1)
 #define RGB_G_OFF() WRITE_REGISTER(0x10180100, 0)
 
 #define RGB_B_ON() WRITE_REGISTER(0x10180200, 1)
 #define RGB_B_OFF() WRITE_REGISTER(0x10180200, 0)
 
 /* Function to turn OFF all RGB LEDs */
 static void rgb_off(void)
 {
     RGB_R_OFF();
     RGB_G_OFF();
     RGB_B_OFF();
 }
 
 int fw_main(void)
 {
     /* Configure GPIO1 pins 22, 23 and 24 as outputs */
     WRITE_REGISTER(0x101C0000,
                    READ_REGISTER(0x101C0000) | 0x01C0);
 
     while (1)
     {
         /* RED LED ON */
         rgb_off();
         RGB_R_ON();
         delay_us(50);
 
         /* GREEN LED ON */
         rgb_off();
         RGB_G_ON();
         delay_us(50);
 
         /* BLUE LED ON */
         rgb_off();
         RGB_B_ON();
         delay_us(50);
 
         /* MAGENTA LED ON (RED + BLUE) */
         rgb_off();
         RGB_R_ON();
         RGB_B_ON();
         delay_us(500);
 
         /* ALL RGB LEDs OFF */
         rgb_off();
         delay_us(50);
     }
 
     return 0;
 }