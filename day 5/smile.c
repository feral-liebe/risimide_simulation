#include "halo.h"


#define printf sim_printf
extern int sim_printf(const char* fmt, ...);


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


#define STEP_SIZE 0.01
#define PI 3.14159265358979


#define X_STEP_BIT 0x04
#define Z_STEP_BIT 0x10
#define X_IDLE 0x67
#define Z_IDLE 0x1C
static unsigned int x_rev = 0;
static unsigned int z_rev = 0;
static unsigned int g0 = X_IDLE;
static unsigned int g1 = Z_IDLE;
static int pos_x = 0, pos_z = 0;
static void pen_up(void) { }
static void pen_down(void) { }
static void x_dir(int fwd) { g0 = fwd ? X_IDLE : (X_IDLE & ~x_rev); delay_us(5); }
static void z_dir(int fwd) { g1 = fwd ? Z_IDLE : (Z_IDLE & ~z_rev); delay_us(5); }


static void x_step(void) {
    WRITE_REGISTER(GPIO0_OUT, g0 | X_STEP_BIT);
    WRITE_REGISTER(GPIO0_OUT, g0 & ~X_STEP_BIT);
    WRITE_REGISTER(GPIO0_OUT, g0 | X_STEP_BIT);
    WRITE_REGISTER(GPIO0_OUT, g0 & ~X_STEP_BIT);
    delay_us(2);
}
static void z_step(void) {
    WRITE_REGISTER(GPIO1_OUT, g1 | Z_STEP_BIT);
    WRITE_REGISTER(GPIO1_OUT, g1 & ~Z_STEP_BIT);
    WRITE_REGISTER(GPIO1_OUT, g1 | Z_STEP_BIT);
    WRITE_REGISTER(GPIO1_OUT, g1 & ~Z_STEP_BIT);
    delay_us(2);
}


static int detect_x_rev(void) {
    static const unsigned int cand[] = {0x01, 0x02, 0x20, 0x40};
    for (int c = 0; c < 4; c++) {
        x_rev = cand[c];
        x_dir(0);
        for (int i = 1; i <= 300; i++) {
            x_step();
            if (!(READ_REGISTER(GPIO0_IN) & X_END)) return i;
        }
        x_dir(1);
    }
    x_rev = 0;
    return -1;
}
static int detect_z_rev(void) {
    static const unsigned int cand[] = {0x04, 0x08};
    for (int c = 0; c < 2; c++) {
        z_rev = cand[c];
        z_dir(0);
        for (int i = 1; i <= 300; i++) {
            z_step();
            if (!(READ_REGISTER(GPIO1_IN) & Z_END)) return i;
        }
        z_dir(1);
    }
    z_rev = 0;
    return -1;
}


static void step_rel(int dx, int dz) {
    if (dx) { x_dir(dx > 0); x_step(); pos_x += dx; }
    if (dz) { z_dir(dz > 0); z_step(); pos_z += dz; }
}


static void move_to(int tx, int tz) {
    int dx = tx - pos_x, dz = tz - pos_z;
    int ax = dx < 0 ? -dx : dx;
    int az = dz < 0 ? -dz : dz;
    int n = ax > az ? ax : az;
    int ex = 0, ez = 0;
    for (int i = 0; i < n; i++) {
        ex += ax; ez += az;
        int sx = 0, sz = 0;
        if (ex >= n) { ex -= n; sx = dx > 0 ? 1 : -1; }
        if (ez >= n) { ez -= n; sz = dz > 0 ? 1 : -1; }
        step_rel(sx, sz);
    }
}
static void draw_arc(int cx, int cz, int r, int sx, int sz, int ex, int ez) {
    int x = sx, z = sz;
    long r2 = (long)r * r;

    pen_up();
    move_to(cx + sx, cz + sz);
    pen_down();

    for (int it = 0; it < 8 * r + 16; it++) {
        int bdx = 0, bdz = 0;
        long best = 0x7FFFFFFF;
        for (int dx = -1; dx <= 1; dx++) {
            for (int dz = -1; dz <= 1; dz++) {
                if (!dx && !dz) continue;
                long dot = -(long)dx * z + (long)dz * x; /* CCW tangent */
                if (dot <= 0) continue;
                long nx = x + dx, nz = z + dz;
                long e = nx * nx + nz * nz - r2;
                if (e < 0) e = -e;
                if (e < best) { best = e; bdx = dx; bdz = dz; }
            }
        }
        step_rel(bdx, bdz);
        x += bdx; z += bdz;

        long ddx = x - ex, ddz = z - ez;
        if (it > 3 && ddx * ddx + ddz * ddz <= 2) break; /* reached the end */
    }
    pen_up();
}


static void draw_circle(int cx, int cz, int r) {
    draw_arc(cx, cz, r, r, 0, r, 0);
}


void fw_main()
{
    int step = 0, steps_x, steps_z, back;
    double l, b;


    WRITE_REGISTER(GPIO0_DIR, 0xE7);
    WRITE_REGISTER(GPIO1_DIR, 0x1C);
    delay_us(20);
    printf("<t:i> <m:fw> Starting Program\n");


    /* ---- measure X ---- */
    step = 0;
    while (!(READ_REGISTER(GPIO0_IN) & X_END)) { x_step(); step++; }
    steps_x = step;
    l = steps_x * STEP_SIZE;
    printf("<t:i> <m:fw> X-Axis End Reached with %d steps\n", steps_x);
    printf("<t:i> <m:fw> Distance is %.2fcm\n", l);


    /* ---- measure Z ---- */
    step = 0;
    while (!(READ_REGISTER(GPIO1_IN) & Z_END)) { z_step(); step++; }
    steps_z = step;
    b = steps_z * STEP_SIZE;
    printf("<t:i> <m:fw> Z-Axis End Reached with %d steps\n", steps_z);
    printf("<t:i> <m:fw> Distance is %.2fcm\n", b);
    printf("<t:i> <m:fw> Total Area: %.2fcm2\n", l * b);


    pos_x = steps_x;
    pos_z = steps_z;


    /* ---- find reverse direction bits ---- */
    back = detect_x_rev();
    if (back < 0) { printf("<t:e> <m:fw> X direction bit not found\n"); while (1) delay_us(10); }
    pos_x -= back;
    printf("<t:i> <m:fw> X reverse bit = 0x%02X\n", x_rev);


    back = detect_z_rev();
    if (back < 0) { printf("<t:e> <m:fw> Z direction bit not found\n"); while (1) delay_us(10); }
    pos_z -= back;
    printf("<t:i> <m:fw> Z reverse bit = 0x%02X\n", z_rev);


    /* ---- circle ---- */
    int cx = steps_x / 2;
    int cz = steps_z / 2;
    int half = (steps_x < steps_z ? steps_x : steps_z) / 2;
    int r = (half * 8) / 10; /* 80% so it stays off the end stops */


    printf("<t:i> <m:fw> Circle radius %d steps\n", r);
    draw_circle(cx, cz, r);
    printf("<t:i> <m:fw> Circle done\n");



    int er = r / 10;
    if (er < 3) er = 3;
    int eye_dx = (r * 35) / 100;
    int eye_dz = (r * 35) / 100;

    draw_arc(cx - eye_dx, cz + eye_dz, er, er, 0, er, 0);
    draw_arc(cx + eye_dx, cz + eye_dz, er, er, 0, er, 0);


    int mr = (r * 55) / 100;
    int mcz = cz + (r * 10) / 100;
    int msx = -(mr * 4) / 5;
    int msz = -(mr * 3) / 5;
    draw_arc(cx, mcz, mr, msx, msz, -msx, msz);

    pen_up();
    printf("<t:i> <m:fw> Smiley done\n");


    while (1) { delay_us(10); }
}
