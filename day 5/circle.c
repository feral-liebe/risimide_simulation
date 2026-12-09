#include "halo.h"

#define GPIO0_DIR 0x40000000
#define GPIO0_IN 0x40000004
#define GPIO0_OUT 0x40000008
#define GPIO1_DIR 0x40000400
#define GPIO1_IN 0x40000404
#define GPIO1_OUT 0x40000408

#define X_END 0x10
#define Z_END 0x40
#define Y_HOME 0x01
#define Y_END 0x02
#define MAX_STEPS 5000

unsigned ybits = 0x60;

void xs(int fwd)
{
    unsigned v = ybits | (fwd ? 0x03 : 0x01);
    WRITE_REGISTER(GPIO0_OUT, v | 0x04);
    WRITE_REGISTER(GPIO0_OUT, v);
}

void zs(int fwd)
{
    unsigned v = fwd ? 0x0C : 0x04;
    WRITE_REGISTER(GPIO1_OUT, v | 0x10);
    WRITE_REGISTER(GPIO1_OUT, v);
}

void pen_down()
{
    int n = 0;
    ybits = 0x60;
    while (!(READ_REGISTER(GPIO1_IN) & Y_END) && n < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0xE0);
        WRITE_REGISTER(GPIO0_OUT, 0x60);
        n++;
    }
}

void pen_up()
{
    int n = 0;
    ybits = 0x20;
    while (!(READ_REGISTER(GPIO1_IN) & Y_HOME) && n < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0xA0);
        WRITE_REGISTER(GPIO0_OUT, 0x20);
        n++;
    }
}

void fw_main()
{
    int step = 0, i = 0, l = 0, b = 0, small = 0;
    int r, x, z, sx, sz, n, a, c;
    WRITE_REGISTER(GPIO0_DIR, 0xE7);
    WRITE_REGISTER(GPIO1_DIR, 0x1C);
    delay_us(20);

    step = 0;
    while (!(READ_REGISTER(GPIO0_IN) & X_END) && step < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0x67);
        WRITE_REGISTER(GPIO0_OUT, 0x63);
        step++;
    }
    l = step;
    i = 0;
    while (i < l / 2) {
        WRITE_REGISTER(GPIO0_OUT, 0x5);
        WRITE_REGISTER(GPIO0_OUT, 0x1);
        i++;
    }

    step = 0;
    while (!(READ_REGISTER(GPIO1_IN) & Z_END) && step < MAX_STEPS) {
        WRITE_REGISTER(GPIO1_OUT, 0x1C);
        WRITE_REGISTER(GPIO1_OUT, 0xC);
        step++;
    }
    b = step;

    if (l > b) {
        small = b;
    } else {
        small = l;
    }

    r = small / 2;
    i = 0;
    while (i < b - b / 2 - r) {
        WRITE_REGISTER(GPIO1_OUT, 0x14);
        WRITE_REGISTER(GPIO1_OUT, 0x4);
        i++;
    }

    pen_down();

    x = 0;
    z = r;
    for (n = 0; n < 8 * r; n++) {
        if (x >= 0 && z < 0) { sx = 1; sz = 1; }
        else if (x > 0 && z >= 0) { sx = -1; sz = 1; }
        else if (x <= 0 && z > 0) { sx = -1; sz = -1; }
        else { sx = 1; sz = -1; }

        a = (x + sx) * (x + sx) + z * z - r * r;
        if (a < 0) a = -a;
        c = x * x + (z + sz) * (z + sz) - r * r;
        if (c < 0) c = -c;

        if (a <= c) { x = x + sx; xs(sx > 0); }
        else { z = z + sz; zs(sz > 0); }
    }

    pen_up();

    while (1)
    {
        delay_us(10);
    }
}#include "halo.h"

#define GPIO0_DIR 0x40000000
#define GPIO0_IN 0x40000004
#define GPIO0_OUT 0x40000008
#define GPIO1_DIR 0x40000400
#define GPIO1_IN 0x40000404
#define GPIO1_OUT 0x40000408

#define X_END 0x10
#define Z_END 0x40
#define Y_HOME 0x01
#define Y_END 0x02
#define MAX_STEPS 5000

unsigned ybits = 0x60;

void xs(int fwd)
{
    unsigned v = ybits | (fwd ? 0x03 : 0x01);
    WRITE_REGISTER(GPIO0_OUT, v | 0x04);
    WRITE_REGISTER(GPIO0_OUT, v);
}

void zs(int fwd)
{
    unsigned v = fwd ? 0x0C : 0x04;
    WRITE_REGISTER(GPIO1_OUT, v | 0x10);
    WRITE_REGISTER(GPIO1_OUT, v);
}

void pen_down()
{
    int n = 0;
    ybits = 0x60;
    while (!(READ_REGISTER(GPIO1_IN) & Y_END) && n < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0xE0);
        WRITE_REGISTER(GPIO0_OUT, 0x60);
        n++;
    }
}

void pen_up()
{
    int n = 0;
    ybits = 0x20;
    while (!(READ_REGISTER(GPIO1_IN) & Y_HOME) && n < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0xA0);
        WRITE_REGISTER(GPIO0_OUT, 0x20);
        n++;
    }
}

void fw_main()
{
    int step = 0, i = 0, l = 0, b = 0, small = 0;
    int r, x, z, sx, sz, n, a, c;
    WRITE_REGISTER(GPIO0_DIR, 0xE7);
    WRITE_REGISTER(GPIO1_DIR, 0x1C);
    delay_us(20);

    step = 0;
    while (!(READ_REGISTER(GPIO0_IN) & X_END) && step < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0x67);
        WRITE_REGISTER(GPIO0_OUT, 0x63);
        step++;
    }
    l = step;
    i = 0;
    while (i < l / 2) {
        WRITE_REGISTER(GPIO0_OUT, 0x5);
        WRITE_REGISTER(GPIO0_OUT, 0x1);
        i++;
    }

    step = 0;
    while (!(READ_REGISTER(GPIO1_IN) & Z_END) && step < MAX_STEPS) {
        WRITE_REGISTER(GPIO1_OUT, 0x1C);
        WRITE_REGISTER(GPIO1_OUT, 0xC);
        step++;
    }
    b = step;

    if (l > b) {
        small = b;
    } else {
        small = l;
    }

    r = small / 2;
    i = 0;
    while (i < b - b / 2 - r) {
        WRITE_REGISTER(GPIO1_OUT, 0x14);
        WRITE_REGISTER(GPIO1_OUT, 0x4);
        i++;
    }

    pen_down();

    x = 0;
    z = r;
    for (n = 0; n < 8 * r; n++) {
        if (x >= 0 && z < 0) { sx = 1; sz = 1; }
        else if (x > 0 && z >= 0) { sx = -1; sz = 1; }
        else if (x <= 0 && z > 0) { sx = -1; sz = -1; }
        else { sx = 1; sz = -1; }

        a = (x + sx) * (x + sx) + z * z - r * r;
        if (a < 0) a = -a;
        c = x * x + (z + sz) * (z + sz) - r * r;
        if (c < 0) c = -c;

        if (a <= c) { x = x + sx; xs(sx > 0); }
        else { z = z + sz; zs(sz > 0); }
    }

    pen_up();

    while (1)
    {
        delay_us(10);
    }
}
