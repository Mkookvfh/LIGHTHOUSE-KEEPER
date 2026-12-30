/* M0: night scene - gradient sky, stars, sea, island, lighthouse and beam */
#include <math.h>
#include <tamtypes.h>
#include <dmaKit.h>
#include <gsKit.h>

#define W 640.0f
#define HORIZON 270.0f
#define RGB(r, g, b) GS_SETREG_RGBAQ((r), (g), (b), 0x80, 0x00)
#define RGBA(r, g, b, a) GS_SETREG_RGBAQ((r), (g), (b), (a), 0x00)

static GSGLOBAL *gs;

/* full-width band with a vertical gradient */
static void band(float y0, float y1, u64 top, u64 bottom)
{
    gsKit_prim_quad_gouraud(gs, 0, y0, W, y0, 0, y1, W, y1, 1, top, top, bottom, bottom);
}

static void tri(float x0, float y0, float x1, float y1, float x2, float y2, u64 c)
{
    gsKit_prim_triangle(gs, x0, y0, x1, y1, x2, y2, 1, c);
}

static void quad(float x0, float y0, float x1, float y1,
                 float x2, float y2, float x3, float y3, u64 c)
{
    tri(x0, y0, x1, y1, x2, y2, c);
    tri(x1, y1, x2, y2, x3, y3, c);
}

static void draw_stars(float t)
{
    int i;
    for (i = 0; i < 80; i++) {
        float x = (float)((i * 197 + 31) % 640);
        float y = (float)((i * 89 + 7) % 220);
        int b = 150 + (int)(70.0f * sinf(t * 2.0f + i));
        gsKit_prim_sprite(gs, x, y, x + 2, y + 2, 1, RGB(b, b, b));
    }
}

static void draw_sea(float t)
{
    int i;
    band(HORIZON, 448, RGB(30, 45, 80), RGB(4, 10, 24));
    /* wave glints: larger and faster towards the viewer */
    for (i = 0; i < 90; i++) {
        float depth = (float)((i * 37) % 90) / 90.0f;
        float y = HORIZON + 4 + depth * 170.0f;
        float x = (float)((i * 149) % 640) + sinf(t * (0.6f + depth) + i) * 14.0f;
        float len = 6.0f + depth * 30.0f;
        tri(x, y, x + len, y - 1.0f - depth * 2.0f, x + len * 2, y,
            RGB(45 + (int)(depth * 20), 70 + (int)(depth * 25), 115));
    }
}

static void draw_island(void)
{
    u64 lit = RGB(46, 52, 62), dark = RGB(24, 28, 40);
    tri(330, 345, 420, 268, 470, 345, lit);
    tri(420, 268, 470, 345, 505, 290, dark);
    tri(470, 345, 505, 290, 590, 345, lit);
    tri(330, 345, 590, 345, 470, 365, dark);
}

static void draw_lighthouse(void)
{
    u64 white = RGB(190, 190, 200), shade = RGB(105, 108, 130);
    u64 red = RGB(150, 45, 50);
    /* tower, lit half and shaded half */
    quad(410, 140, 425, 140, 400, 280, 425, 280, white);
    quad(425, 140, 440, 140, 425, 280, 450, 280, shade);
    quad(406, 180, 444, 180, 404, 200, 446, 200, red);
    /* gallery, lamp room, roof */
    quad(402, 136, 448, 136, 402, 142, 448, 142, RGB(40, 40, 52));
    quad(412, 116, 438, 116, 412, 136, 438, 136, RGB(255, 224, 140));
    tri(407, 116, 425, 98, 443, 116, red);
}

/* additive cone that sweeps around the lamp room */
static void draw_beam(float t)
{
    float c = cosf(t * 0.7f), s = sinf(t * 0.7f);
    float x = 425.0f + c * 620.0f;
    float y = 126.0f + s * 40.0f;
    float spread = 18.0f + fabsf(s) * 60.0f;
    int a = 40 + (int)(40.0f * fabsf(c));

    gsKit_set_primalpha(gs, GS_SETREG_ALPHA(0, 2, 0, 1, 0), 0);
    gsKit_prim_triangle_gouraud(gs, 425, 126, x, y - spread, x, y + spread, 1,
                                RGBA(255, 230, 160, a), RGBA(255, 230, 160, 0),
                                RGBA(255, 230, 160, 0));
    gsKit_set_primalpha(gs, GS_SETREG_ALPHA(0, 1, 0, 1, 0), 0);
}

int main(void)
{
    float t = 0.0f;

    gs = gsKit_init_global();
    gs->PSM = GS_PSM_CT24;
    gs->ZBuffering = GS_SETTING_OFF;
    gs->PrimAlphaEnable = GS_SETTING_ON;

    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC,
                D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
    dmaKit_chan_init(DMA_CHANNEL_GIF);
    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);

    for (;;) {
        gsKit_clear(gs, RGB(6, 8, 28));
        band(0, 180, RGB(6, 8, 28), RGB(34, 34, 80));
        band(180, HORIZON, RGB(34, 34, 80), RGB(96, 70, 110));
        draw_stars(t);
        draw_sea(t);
        draw_island();
        draw_lighthouse();
        draw_beam(t);

        gsKit_queue_exec(gs);
        gsKit_sync_flip(gs);
        t += 1.0f / 60.0f;
    }
    return 0;
}
