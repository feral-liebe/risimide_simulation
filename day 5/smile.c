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

unsigned ybits = 0x20;
int px = 0, pz = 0;

void xs(int fwd)
{
    unsigned v = ybits | (fwd ? 0x03 : 0x01);
    WRITE_REGISTER(GPIO0_OUT, v | 0x04);
    WRITE_REGISTER(GPIO0_OUT, v);
    px += fwd ? 1 : -1;
}

void zs(int fwd)
{
    unsigned v = fwd ? 0x0C : 0x04;
    WRITE_REGISTER(GPIO1_OUT, v | 0x10);
    WRITE_REGISTER(GPIO1_OUT, v);
    pz += fwd ? 1 : -1;
}

void pen_down()
{
    int n = 0;
    ybits = 0x20;
    while (!(READ_REGISTER(GPIO1_IN) & Y_HOME) && n < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0xA0);
        WRITE_REGISTER(GPIO0_OUT, 0x20);
        n++;
    }
}

void pen_up()
{
    int n = 0;
    ybits = 0x60;
    while (!(READ_REGISTER(GPIO1_IN) & Y_END) && n < MAX_STEPS) {
        WRITE_REGISTER(GPIO0_OUT, 0xE0);
        WRITE_REGISTER(GPIO0_OUT, 0x60);
        n++;
    }
}

void move_to(int tx, int tz)
{
    while (pz < tz) zs(1);
    while (pz > tz) zs(0);
    while (px < tx) xs(1);
    while (px > tx) xs(0);
}

void arc(int cx, int cz, int rad, int steps)
{
    int n, x, z, sx, sz, a, c;

    pen_down();

    for (n = 0; n < steps; n++) {
        x = px - cx;
        z = pz - cz;

        if (x >= 0 && z < 0) { sx = 1; sz = 1; }
        else if (x > 0 && z >= 0) { sx = -1; sz = 1; }
        else if (x <= 0 && z > 0) { sx = -1; sz = -1; }
        else { sx = 1; sz = -1; }

        a = (x + sx) * (x + sx) + z * z - rad * rad;
        if (a < 0) a = -a;
        c = x * x + (z + sz) * (z + sz) - rad * rad;
        if (c < 0) c = -c;

        if (a <= c) xs(sx > 0);
        else zs(sz > 0);
    }

    pen_up();
}

void fw_main()
{
    int step = 0, i = 0, l = 0, b = 0, small = 0;
    int r, e, m, ex, ec, es;
    WRITE_REGISTER(GPIO0_DIR, 0xE7);
    WRITE_REGISTER(GPIO1_DIR, 0x1C);
    delay_us(20);

    pen_up();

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
    px = 0;

    step = 0;
    while (!(READ_REGISTER(GPIO1_IN) & Z_END) && step < MAX_STEPS) {
        WRITE_REGISTER(GPIO1_OUT, 0x1C);
        WRITE_REGISTER(GPIO1_OUT, 0xC);
        step++;
    }
    b = step;
    pz = b - b / 2;

    if (l > b) {
        small = b;
    } else {
        small = l;
    }

    r = small / 2;
    e = r / 8;
    if (e < 1) e = 1;
    m = 2 * r / 3;
    ex = r / 3;
    ec = r / 3;
    es = ec + e;

    move_to(0, r);
    arc(0, 0, r, 8 * r);

    move_to(-ex, es);
    arc(-ex, ec, e, 8 * e);
    move_to(0, es);

    move_to(ex, es);
    arc(ex, ec, e, 8 * e);
    move_to(0, es);

    move_to(-m, 0);
    arc(0, 0, m, 4 * m);

    while (1)
    {
        delay_us(10);
    }
}s
