/*
 * Reef Runner - an original first-person raycaster for the Flipper Zero.
 *
 * You swim through a small coral maze, collect every pearl and zap drifting
 * jellyfish with a bubble shot. Everything is drawn procedurally with canvas
 * primitives; there are no bitmaps and no assets borrowed from other games.
 *
 * Engine: classic DDA raycaster (one ray per 2-pixel column, 64 rays for the
 * 128x64 screen). Wall height = SCREEN_H / perpendicular distance. Distance
 * shading is done with dithering because the display is 1-bit.
 *
 * Controls: Up/Down move, Left/Right turn, OK shoot (or restart), Back exit.
 */

#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <math.h>
#include <stdio.h>

#define SCREEN_W 128
#define SCREEN_H 64
#define COL_W 2 // pixels per ray column
#define NUM_RAYS (SCREEN_W / COL_W)

#define MAP_W 16
#define MAP_H 12

#define MAX_PEARLS 8
#define MAX_JELLY 4

#define TICK_MS 33
#define DT (TICK_MS / 1000.0f)
#define MOVE_SPEED 2.4f // cells per second
#define TURN_SPEED 2.2f // radians per second
#define FOV_PLANE 0.66f // camera plane length (about 66 degrees of view)
#define START_HEALTH 3
#define SHOT_COOLDOWN 12 // ticks
#define SHOT_FX_TICKS 6
#define INVULN_TICKS 45

// Original hand-made level. '#' coral wall, '.' water, 'S' start,
// 'p' pearl, 'j' jellyfish.
static const char* const level_map[MAP_H] = {
    "################",
    "#S...#.....p...#",
    "#.##.#.###.###.#",
    "#.#p...#...#...#",
    "#.#.####.###.#.#",
    "#...#..j.....#.#",
    "###.#.#####.##.#",
    "#p..#.....#.p..#",
    "#.#####.#.####.#",
    "#.....#.#...j..#",
    "#.###.#.###.##p#",
    "################",
};

typedef enum {
    PhasePlaying,
    PhaseWon,
    PhaseLost,
} Phase;

typedef struct {
    float x, y;
    bool alive; // pearl: not yet collected, jellyfish: not yet zapped
    uint8_t stun; // jellyfish: ticks left before it moves again
} Thing;

typedef struct {
    float x, y, angle;
    uint8_t health;
    uint8_t invuln;
    uint8_t cooldown;
    uint8_t shot_fx;
    uint16_t score;
    uint8_t pearls_total;
    uint8_t pearls_got;
    Phase phase;
    Thing pearls[MAX_PEARLS];
    uint8_t pearl_count;
    Thing jelly[MAX_JELLY];
    uint8_t jelly_count;
    bool held_up, held_down, held_left, held_right;
    float zbuf[NUM_RAYS]; // wall distance per column, used to hide sprites
} Game;

typedef struct {
    Game game;
    FuriMutex* mutex;
} App;

// ---------------------------------------------------------------- helpers

static bool is_wall(int cx, int cy) {
    if(cx < 0 || cy < 0 || cx >= MAP_W || cy >= MAP_H) return true;
    return level_map[cy][cx] == '#';
}

// True when a circle-ish body of radius 0.2 at (x, y) is free of walls.
static bool body_free(float x, float y) {
    const float r = 0.2f;
    return !is_wall((int)(x - r), (int)(y - r)) && !is_wall((int)(x + r), (int)(y - r)) &&
           !is_wall((int)(x - r), (int)(y + r)) && !is_wall((int)(x + r), (int)(y + r));
}

static void try_move(float* x, float* y, float dx, float dy) {
    // Axis-separated movement lets the player slide along walls.
    if(body_free(*x + dx, *y)) *x += dx;
    if(body_free(*x, *y + dy)) *y += dy;
}

static void game_reset(Game* g) {
    memset(g, 0, sizeof(Game));
    g->health = START_HEALTH;
    g->phase = PhasePlaying;
    for(int cy = 0; cy < MAP_H; cy++) {
        for(int cx = 0; cx < MAP_W; cx++) {
            char c = level_map[cy][cx];
            float fx = cx + 0.5f, fy = cy + 0.5f;
            if(c == 'S') {
                g->x = fx;
                g->y = fy;
                g->angle = 0.0f; // facing +x (east)
            } else if(c == 'p' && g->pearl_count < MAX_PEARLS) {
                g->pearls[g->pearl_count++] = (Thing){fx, fy, true, 0};
            } else if(c == 'j' && g->jelly_count < MAX_JELLY) {
                g->jelly[g->jelly_count++] = (Thing){fx, fy, true, 0};
            }
        }
    }
    g->pearls_total = g->pearl_count;
}

// ----------------------------------------------------------------- update

static void game_shoot(Game* g) {
    if(g->cooldown) return;
    g->cooldown = SHOT_COOLDOWN;
    g->shot_fx = SHOT_FX_TICKS;

    float dx = cosf(g->angle), dy = sinf(g->angle);
    float wall = g->zbuf[NUM_RAYS / 2]; // wall distance straight ahead
    int best = -1;
    float best_d = 1e9f;
    for(int i = 0; i < g->jelly_count; i++) {
        Thing* j = &g->jelly[i];
        if(!j->alive) continue;
        float rx = j->x - g->x, ry = j->y - g->y;
        float forward = rx * dx + ry * dy;
        float side = -rx * dy + ry * dx;
        // The bubble flies straight ahead and stops at the first wall.
        if(forward > 0.1f && forward < wall && fabsf(side) < 0.4f && forward < best_d) {
            best = i;
            best_d = forward;
        }
    }
    if(best >= 0) {
        g->jelly[best].alive = false;
        g->score += 5;
    }
}

static void game_tick(Game* g) {
    if(g->phase != PhasePlaying) return;
    if(g->cooldown) g->cooldown--;
    if(g->shot_fx) g->shot_fx--;
    if(g->invuln) g->invuln--;

    // Player movement and turning.
    if(g->held_left) g->angle -= TURN_SPEED * DT;
    if(g->held_right) g->angle += TURN_SPEED * DT;
    float step = 0;
    if(g->held_up) step += MOVE_SPEED * DT;
    if(g->held_down) step -= MOVE_SPEED * DT;
    if(step != 0) try_move(&g->x, &g->y, cosf(g->angle) * step, sinf(g->angle) * step);

    // Pearls.
    for(int i = 0; i < g->pearl_count; i++) {
        Thing* p = &g->pearls[i];
        if(!p->alive) continue;
        float dx = p->x - g->x, dy = p->y - g->y;
        if(dx * dx + dy * dy < 0.25f) {
            p->alive = false;
            g->pearls_got++;
            g->score += 10;
        }
    }

    // Jellyfish drift slowly toward the player when close enough.
    for(int i = 0; i < g->jelly_count; i++) {
        Thing* j = &g->jelly[i];
        if(!j->alive) continue;
        if(j->stun) {
            j->stun--;
            continue;
        }
        float dx = g->x - j->x, dy = g->y - j->y;
        float d2 = dx * dx + dy * dy;
        if(d2 < 0.2f) {
            if(!g->invuln) {
                g->invuln = INVULN_TICKS;
                if(g->health) g->health--;
                j->stun = 40; // sting: this jellyfish freezes for 40 ticks; the player is invulnerable for INVULN_TICKS
            }
        } else if(d2 < 36.0f) {
            float inv = 0.7f * DT / sqrtf(d2);
            try_move(&j->x, &j->y, dx * inv, dy * inv);
        }
    }

    if(g->health == 0) {
        g->phase = PhaseLost;
    } else if(g->pearls_got >= g->pearls_total) {
        g->phase = PhaseWon;
    }
}

// ----------------------------------------------------------------- render

// Dithered vertical wall slice. level 0 = nearest (solid) ... 3 = farthest.
static void draw_slice(Canvas* canvas, int x, int y0, int y1, int level) {
    if(level <= 0) {
        for(int dx = 0; dx < COL_W; dx++) canvas_draw_line(canvas, x + dx, y0, x + dx, y1);
        return;
    }
    for(int y = y0; y <= y1; y++) {
        for(int dx = 0; dx < COL_W; dx++) {
            int px = x + dx;
            bool on;
            if(level == 1) {
                on = ((px + y) & 1) == 0; // checkerboard, about 50%
            } else if(level == 2) {
                on = ((px & 1) == 0) && ((y & 1) == 0); // about 25%
            } else {
                on = (y == y0 || y == y1) || (((px & 3) == 0) && ((y & 3) == 0)); // outline
            }
            if(on) canvas_draw_dot(canvas, px, y);
        }
    }
}

static void render_walls(Canvas* canvas, Game* g) {
    float dirx = cosf(g->angle), diry = sinf(g->angle);
    float planex = -diry * FOV_PLANE, planey = dirx * FOV_PLANE;

    for(int col = 0; col < NUM_RAYS; col++) {
        float cam = 2.0f * col / NUM_RAYS - 1.0f;
        float rdx = dirx + planex * cam, rdy = diry + planey * cam;
        int mx = (int)g->x, my = (int)g->y;
        // Distance the ray travels to cross one whole cell on each axis.
        float ddx = (rdx == 0) ? 1e9f : fabsf(1.0f / rdx);
        float ddy = (rdy == 0) ? 1e9f : fabsf(1.0f / rdy);
        int stepx, stepy;
        float sidex, sidey;
        if(rdx < 0) {
            stepx = -1;
            sidex = (g->x - mx) * ddx;
        } else {
            stepx = 1;
            sidex = (mx + 1.0f - g->x) * ddx;
        }
        if(rdy < 0) {
            stepy = -1;
            sidey = (g->y - my) * ddy;
        } else {
            stepy = 1;
            sidey = (my + 1.0f - g->y) * ddy;
        }

        // DDA: hop from grid line to grid line until a wall cell is hit.
        bool side_y = false;
        for(int guard = 0; guard < 64; guard++) {
            if(sidex < sidey) {
                sidex += ddx;
                mx += stepx;
                side_y = false;
            } else {
                sidey += ddy;
                my += stepy;
                side_y = true;
            }
            if(is_wall(mx, my)) break;
        }
        float dist = side_y ? (sidey - ddy) : (sidex - ddx);
        if(dist < 0.05f) dist = 0.05f;
        g->zbuf[col] = dist;

        int h = (int)(SCREEN_H / dist);
        if(h > SCREEN_H) h = SCREEN_H;
        int y0 = (SCREEN_H - h) / 2, y1 = y0 + h - 1;

        int level = dist < 1.8f ? 0 : dist < 3.5f ? 1 : dist < 6.0f ? 2 : 3;
        if(side_y && level < 3) level++; // walls facing the other way look darker
        draw_slice(canvas, col * COL_W, y0, y1, level);

        // Sparse "sand" dots on the floor under the wall for a sense of depth.
        for(int y = y1 + 2; y < SCREEN_H; y += 3 + (y - y1) / 8) {
            if(((col + y) & 3) == 0) canvas_draw_dot(canvas, col * COL_W, y);
        }
    }
}

static void render_pearl(Canvas* canvas, int sx, int size) {
    int r = size / 7;
    if(r < 1) r = 1;
    int cy = SCREEN_H / 2 + size / 4;
    canvas_draw_circle(canvas, sx, cy, r);
    if(r > 2) canvas_draw_dot(canvas, sx - r / 2, cy - r / 2); // glint
}

static void render_jelly(Canvas* canvas, int sx, int size, uint32_t tick) {
    int r = size / 4;
    if(r < 1) r = 1;
    int cy = SCREEN_H / 2 - size / 8;
    canvas_draw_disc(canvas, sx, cy, r);
    // Tentacles wave a little with time.
    int wave = ((tick / 4) & 1) ? 1 : -1;
    for(int t = -1; t <= 1; t++) {
        int tx = sx + t * r / 2;
        canvas_draw_line(canvas, tx, cy + r, tx + wave * t, cy + r + size / 4);
    }
}

// Draws pearls and jellyfish back to front using the wall depth buffer.
static void render_sprites(Canvas* canvas, Game* g, uint32_t tick) {
    float dirx = cosf(g->angle), diry = sinf(g->angle);
    float planex = -diry * FOV_PLANE, planey = dirx * FOV_PLANE;
    float inv_det = 1.0f / (planex * diry - dirx * planey);

    typedef struct {
        float depth;
        int sx, size;
        bool is_jelly;
    } Item;
    Item items[MAX_PEARLS + MAX_JELLY];
    int n = 0;

    for(int pass = 0; pass < 2; pass++) {
        int count = pass ? g->jelly_count : g->pearl_count;
        Thing* list = pass ? g->jelly : g->pearls;
        for(int i = 0; i < count; i++) {
            if(!list[i].alive) continue;
            float rx = list[i].x - g->x, ry = list[i].y - g->y;
            float tx = inv_det * (diry * rx - dirx * ry);
            float ty = inv_det * (-planey * rx + planex * ry);
            if(ty < 0.25f) continue; // behind or too close
            int sx = (int)(SCREEN_W / 2 * (1.0f + tx / ty));
            int col = sx / COL_W;
            if(col < 0 || col >= NUM_RAYS) continue;
            if(g->zbuf[col] < ty) continue; // hidden behind a wall
            int size = (int)(SCREEN_H / ty);
            if(size > 2 * SCREEN_H) size = 2 * SCREEN_H;
            // Insertion sort, farthest first.
            int k = n++;
            while(k > 0 && items[k - 1].depth < ty) {
                items[k] = items[k - 1];
                k--;
            }
            items[k] = (Item){ty, sx, size, pass == 1};
        }
    }
    for(int i = 0; i < n; i++) {
        if(items[i].is_jelly) {
            render_jelly(canvas, items[i].sx, items[i].size, tick);
        } else {
            render_pearl(canvas, items[i].sx, items[i].size);
        }
    }
}

static void render_hud(Canvas* canvas, Game* g) {
    char buf[32];
    canvas_set_color(canvas, ColorWhite);
    canvas_draw_box(canvas, 0, 0, SCREEN_W, 9);
    canvas_set_color(canvas, ColorBlack);
    canvas_set_font(canvas, FontSecondary);
    snprintf(buf, sizeof(buf), "Pearls %u/%u  Score %u", g->pearls_got, g->pearls_total, g->score);
    canvas_draw_str(canvas, 1, 8, buf);
    // Health as small boxes on the right.
    for(int i = 0; i < START_HEALTH; i++) {
        int x = SCREEN_W - 8 - i * 8;
        if(i < g->health) {
            canvas_draw_box(canvas, x, 2, 6, 5);
        } else {
            canvas_draw_frame(canvas, x, 2, 6, 5);
        }
    }
    canvas_draw_line(canvas, 0, 9, SCREEN_W - 1, 9);
}

static void render_crosshair_and_shot(Canvas* canvas, Game* g) {
    int cx = SCREEN_W / 2, cy = SCREEN_H / 2 + 4;
    canvas_set_color(canvas, ColorWhite);
    canvas_draw_box(canvas, cx - 3, cy - 3, 7, 7);
    canvas_set_color(canvas, ColorBlack);
    canvas_draw_dot(canvas, cx, cy);
    canvas_draw_dot(canvas, cx - 2, cy);
    canvas_draw_dot(canvas, cx + 2, cy);
    canvas_draw_dot(canvas, cx, cy - 2);
    canvas_draw_dot(canvas, cx, cy + 2);
    if(g->shot_fx) {
        // Bubbles rising along the shot direction.
        for(int i = 0; i < 3; i++) {
            int r = 1 + (SHOT_FX_TICKS - g->shot_fx + i) / 2;
            canvas_draw_circle(canvas, cx + (i - 1) * 3, cy + 18 - (SHOT_FX_TICKS - g->shot_fx) * 4 - i * 4, r);
        }
    }
}

static void render_end_screen(Canvas* canvas, Game* g) {
    char buf[32];
    canvas_set_color(canvas, ColorWhite);
    canvas_draw_box(canvas, 14, 14, 100, 38);
    canvas_set_color(canvas, ColorBlack);
    canvas_draw_frame(canvas, 14, 14, 100, 38);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str_aligned(
        canvas, 64, 20, AlignCenter, AlignCenter, g->phase == PhaseWon ? "Reef cleared!" : "Stung out!");
    canvas_set_font(canvas, FontSecondary);
    snprintf(buf, sizeof(buf), "Score: %u", g->score);
    canvas_draw_str_aligned(canvas, 64, 32, AlignCenter, AlignCenter, buf);
    canvas_draw_str_aligned(canvas, 64, 44, AlignCenter, AlignCenter, "OK: again  Back: exit");
}

static void render_callback(Canvas* canvas, void* ctx) {
    App* app = ctx;
    furi_mutex_acquire(app->mutex, FuriWaitForever);
    Game* g = &app->game;
    canvas_clear(canvas);
    canvas_set_color(canvas, ColorBlack);
    render_walls(canvas, g);
    render_sprites(canvas, g, furi_get_tick() / TICK_MS);
    if(g->phase == PhasePlaying) render_crosshair_and_shot(canvas, g);
    render_hud(canvas, g);
    if(g->phase != PhasePlaying) render_end_screen(canvas, g);
    furi_mutex_release(app->mutex);
}

// ------------------------------------------------------------------ input

static void input_callback(InputEvent* event, void* ctx) {
    FuriMessageQueue* queue = ctx;
    furi_message_queue_put(queue, event, 0);
}

static bool handle_input(App* app, const InputEvent* e) {
    Game* g = &app->game;
    bool pressed = (e->type == InputTypePress);
    bool released = (e->type == InputTypeRelease);

    if(e->type == InputTypeShort && e->key == InputKeyBack) return false;

    if(pressed || released) {
        switch(e->key) {
        case InputKeyUp:
            g->held_up = pressed;
            break;
        case InputKeyDown:
            g->held_down = pressed;
            break;
        case InputKeyLeft:
            g->held_left = pressed;
            break;
        case InputKeyRight:
            g->held_right = pressed;
            break;
        case InputKeyOk:
            if(pressed) {
                if(g->phase == PhasePlaying) {
                    game_shoot(g);
                } else {
                    game_reset(g);
                }
            }
            break;
        default:
            break;
        }
    }
    return true;
}

// ------------------------------------------------------------------- main

int32_t reef_runner_app(void* p) {
    UNUSED(p);

    App* app = malloc(sizeof(App));
    app->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    game_reset(&app->game);
    // Fill the depth buffer once so a shot before the first frame is safe.
    for(int i = 0; i < NUM_RAYS; i++) app->game.zbuf[i] = 100.0f;

    FuriMessageQueue* queue = furi_message_queue_alloc(16, sizeof(InputEvent));

    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, render_callback, app);
    view_port_input_callback_set(view_port, input_callback, queue);

    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);

    bool running = true;
    InputEvent event;
    uint32_t next_tick = furi_get_tick() + TICK_MS;
    while(running) {
        // Game steps run on elapsed time, so input events never delay or skip them.
        uint32_t now = furi_get_tick();
        if((int32_t)(now - next_tick) >= 0) {
            furi_mutex_acquire(app->mutex, FuriWaitForever);
            game_tick(&app->game);
            furi_mutex_release(app->mutex);
            next_tick += TICK_MS;
            // After a long stall, resynchronise instead of running a burst of ticks.
            if((int32_t)(now - next_tick) > 4 * (int32_t)TICK_MS) next_tick = now + TICK_MS;
            view_port_update(view_port);
            now = furi_get_tick();
        }
        // Drain input until the next tick is due (short timeout, at most TICK_MS).
        int32_t wait = (int32_t)(next_tick - now);
        if(wait < 0) wait = 0;
        if(wait > (int32_t)TICK_MS) wait = TICK_MS;
        if(furi_message_queue_get(queue, &event, (uint32_t)wait) == FuriStatusOk) {
            furi_mutex_acquire(app->mutex, FuriWaitForever);
            running = handle_input(app, &event);
            furi_mutex_release(app->mutex);
            view_port_update(view_port);
        }
    }

    gui_remove_view_port(gui, view_port);
    furi_record_close(RECORD_GUI);
    view_port_free(view_port);
    furi_message_queue_free(queue);
    furi_mutex_free(app->mutex);
    free(app);
    return 0;
}
