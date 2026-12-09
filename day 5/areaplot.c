#include "halo.h"


#define GPIO0_DIR 0x40000000
#define GPIO0_IN 0x40000004
#define GPIO0_OUT 0x40000008
#define GPIO1_DIR 0x40000400
#define GPIO1_IN 0x40000404
#define GPIO1_OUT 0x40000408

#define X_HOME 0x08
#define X_END 0x10

#define Z_HOME 0x20
#define Z_END 0x40

void fw_main()
{
    int step = 0;
    double l, b;
    WRITE_REGISTER(GPIO0_DIR, 0xE7);
    WRITE_REGISTER(GPIO1_DIR, 0x1C);
    delay_us(20);

    step = 0;
    while (!(READ_REGISTER(GPIO0_IN) & X_END)) {
        WRITE_REGISTER(GPIO0_OUT, 0x67);
        WRITE_REGISTER(GPIO0_OUT, 0x63);
        WRITE_REGISTER(GPIO0_OUT, 0x67);
        WRITE_REGISTER(GPIO0_OUT, 0x63);
        delay_us(2);
    }


    while (!(READ_REGISTER(GPIO1_IN) & Z_END)) {
        WRITE_REGISTER(GPIO1_OUT, 0x1C);
        WRITE_REGISTER(GPIO1_OUT, 0xC);
        WRITE_REGISTER(GPIO1_OUT, 0x1C);
        WRITE_REGISTER(GPIO1_OUT, 0xC);
        delay_us(2);
    }

    while (1)
    {
        delay_us(10);
    }
}
