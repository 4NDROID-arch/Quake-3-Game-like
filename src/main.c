#include <stdint.h>
#include <psxgpu.h>

#define SCREEN_W 320
#define SCREEN_H 240
#define OT_LENGTH 8
#define BUFFER_LENGTH 4096

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    uint32_t ot[OT_LENGTH];
    uint8_t buffer[BUFFER_LENGTH];
} Frame;

static Frame frames[2];
static int active = 0;
static uint8_t *next_packet;

static void init_frame(Frame *f, int y) {
    SetDefDrawEnv(&f->draw, 0, y, SCREEN_W, SCREEN_H);
    SetDefDispEnv(&f->disp, 0, y, SCREEN_W, SCREEN_H);

    setRGB0(&f->draw, 5, 8, 18);
    f->draw.isbg = 1;
}

static void init_video(void) {
    ResetGraph(0);
    FntLoad(960, 0);

    init_frame(&frames[0], 0);
    init_frame(&frames[1], SCREEN_H);

    ClearOTagR(frames[0].ot, OT_LENGTH);
    ClearOTagR(frames[1].ot, OT_LENGTH);

    next_packet = frames[0].buffer;

    SetDispMask(1);
}

static void draw_tile(
    int x, int y, int w, int h,
    int r, int g, int b
) {
    TILE *tile = (TILE *)next_packet;

    next_packet += sizeof(TILE);

    setTile(tile);
    setXY0(tile, x, y);
    setWH(tile, w, h);
    setRGB0(tile, r, g, b);

    addPrim(&frames[active].ot[1], tile);
}

static void draw_text(int x, int y, const char *str) {
    next_packet = (uint8_t *)FntSort(
        &frames[active].ot[0],
        next_packet,
        x, y, str
    );
}

static void render(void) {
    Frame *draw = &frames[active];
    Frame *display = &frames[active ^ 1];

    DrawSync(0);
    VSync(0);

    PutDispEnv(&display->disp);
    DrawOTagEnv(&draw->ot[OT_LENGTH - 1], &draw->draw);

    active ^= 1;

    ClearOTagR(frames[active].ot, OT_LENGTH);
    next_packet = frames[active].buffer;
}

int main(void) {
    init_video();

    for (;;) {
        draw_tile(0, 0, 320, 240, 5, 8, 18);
        draw_tile(18, 35, 284, 3, 0, 150, 255);
        draw_tile(18, 185, 284, 3, 0, 150, 255);

        draw_text(105, 75, "NITRO ARENA");
        draw_text(90, 105, "PLAYSTATION 1");
        draw_text(65, 145, "INITIAL BUILD 0.1.0");

        render();
    }

    return 0;
}