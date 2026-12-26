/*
 * Hello World
 *
 * The smallest useful Flipper Zero app: it draws text, reacts to buttons and
 * gives back everything it took from the system before it exits. Walkthrough:
 * ../../create-an-app.md
 */

#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>

#define TAG "HelloWorld"

typedef struct {
    FuriMutex* mutex; // the GUI thread draws while the app thread counts
    uint32_t presses;
} HelloState;

// Runs in the GUI thread every time the screen needs drawing. Only draw here.
static void draw_callback(Canvas* canvas, void* ctx) {
    HelloState* state = ctx;
    furi_mutex_acquire(state->mutex, FuriWaitForever);
    uint32_t presses = state->presses;
    furi_mutex_release(state->mutex);

    char line[32];
    snprintf(line, sizeof(line), "OK pressed: %lu", (unsigned long)presses);

    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str_aligned(canvas, 64, 14, AlignCenter, AlignCenter, "Hello, World!");
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str_aligned(canvas, 64, 34, AlignCenter, AlignCenter, line);
    canvas_draw_str_aligned(canvas, 64, 56, AlignCenter, AlignCenter, "OK: say hi   Back: exit");
}

// Runs in the GUI thread for every button event. Hand it to the app thread.
static void input_callback(InputEvent* event, void* ctx) {
    FuriMessageQueue* queue = ctx;
    furi_message_queue_put(queue, event, FuriWaitForever);
}

// Entry point: the name must match entry_point in application.fam.
int32_t hello_world_app(void* p) {
    UNUSED(p);
    FURI_LOG_I(TAG, "Hello from the log"); // read it with the CLI command: log info

    // 1. Allocate what the app needs.
    HelloState* state = malloc(sizeof(HelloState)); // Flipper's malloc zeroes memory
    state->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(InputEvent));

    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, draw_callback, state);
    view_port_input_callback_set(view_port, input_callback, queue);

    // 2. Open system services ("records") and show the screen.
    Gui* gui = furi_record_open(RECORD_GUI);
    NotificationApp* notifications = furi_record_open(RECORD_NOTIFICATION);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);

    // 3. Sleep until a button event arrives, handle it, repeat.
    InputEvent event;
    while(furi_message_queue_get(queue, &event, FuriWaitForever) == FuriStatusOk) {
        if(event.type != InputTypeShort) continue;

        if(event.key == InputKeyBack) break;

        if(event.key == InputKeyOk) {
            furi_mutex_acquire(state->mutex, FuriWaitForever);
            state->presses++;
            furi_mutex_release(state->mutex);
            notification_message(notifications, &sequence_blink_green_100);
            view_port_update(view_port); // ask for a redraw
        }
    }

    // 4. Clean up in reverse order. Nothing frees this for you.
    gui_remove_view_port(gui, view_port);
    furi_record_close(RECORD_NOTIFICATION);
    furi_record_close(RECORD_GUI);
    view_port_free(view_port);
    furi_message_queue_free(queue);
    furi_mutex_free(state->mutex);
    free(state);
    return 0;
}
