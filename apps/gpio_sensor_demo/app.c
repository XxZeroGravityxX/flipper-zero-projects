/*
 * GPIO Sensor Demo
 *
 * Minimal starting point for a pulse-counter style sensor reader (for example a
 * Geiger module or an ultrasonic detector with a digital output). It reads one
 * header pin as a digital input, counts rising edges by polling and shows the
 * level and the count.
 *
 * Compile-checked with ufbt (release SDK 1.5.1); not tested on hardware. Build
 * with an SDK that matches your firmware; API names can differ between versions.
 *
 * Hardware: use 3.3 V logic only. Never connect more than 3.3 V to a GPIO pin.
 * Pin used: gpio_ext_pc3 (header pin 7, labelled C3). Change SENSOR_PIN to suit.
 */

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <input/input.h>
#include <stdio.h>

#define SENSOR_PIN (&gpio_ext_pc3)

typedef struct {
    bool level;
    uint32_t count;
} SensorState;

typedef struct {
    FuriMutex* mutex;
    SensorState state;
} SensorApp;

static void render_callback(Canvas* canvas, void* ctx) {
    SensorApp* app = ctx;
    furi_mutex_acquire(app->mutex, FuriWaitForever);
    char buf[32];
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 2, 12, "GPIO sensor demo");
    canvas_set_font(canvas, FontSecondary);
    snprintf(buf, sizeof(buf), "Pin C3: %s", app->state.level ? "HIGH" : "LOW");
    canvas_draw_str(canvas, 2, 30, buf);
    snprintf(buf, sizeof(buf), "Pulses: %lu", (unsigned long)app->state.count);
    canvas_draw_str(canvas, 2, 44, buf);
    canvas_draw_str(canvas, 2, 60, "OK: reset   Back: exit");
    furi_mutex_release(app->mutex);
}

static void input_callback(InputEvent* event, void* ctx) {
    FuriMessageQueue* queue = ctx;
    furi_message_queue_put(queue, event, FuriWaitForever);
}

int32_t gpio_sensor_demo_app(void* p) {
    UNUSED(p);

    SensorApp* app = malloc(sizeof(SensorApp));
    app->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    app->state.level = false;
    app->state.count = 0;

    FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(InputEvent));

    furi_hal_gpio_init(SENSOR_PIN, GpioModeInput, GpioPullDown, GpioSpeedLow);

    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, render_callback, app);
    view_port_input_callback_set(view_port, input_callback, queue);

    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);

    bool running = true;
    bool last_level = furi_hal_gpio_read(SENSOR_PIN);
    app->state.level = last_level;
    uint32_t last_update = furi_get_tick();
    InputEvent event;

    while(running) {
        bool changed = false;
        // Short timeout doubles as the polling interval (about 1 ms).
        if(furi_message_queue_get(queue, &event, 1) == FuriStatusOk) {
            if(event.type == InputTypeShort && event.key == InputKeyBack) {
                running = false;
            } else if(event.type == InputTypeShort && event.key == InputKeyOk) {
                furi_mutex_acquire(app->mutex, FuriWaitForever);
                app->state.count = 0;
                furi_mutex_release(app->mutex);
                changed = true;
            }
        }

        bool level = furi_hal_gpio_read(SENSOR_PIN);
        furi_mutex_acquire(app->mutex, FuriWaitForever);
        app->state.level = level;
        if(level && !last_level) {
            app->state.count++; // rising edge = one pulse
        }
        furi_mutex_release(app->mutex);
        if(level != last_level) changed = true;
        last_level = level;

        // Redraw only on a change, or at most every 50 ms.
        if(changed || (furi_get_tick() - last_update) >= 50) {
            view_port_update(view_port);
            last_update = furi_get_tick();
        }
    }

    furi_hal_gpio_init(SENSOR_PIN, GpioModeAnalog, GpioPullNo, GpioSpeedLow);
    gui_remove_view_port(gui, view_port);
    furi_record_close(RECORD_GUI);
    view_port_free(view_port);
    furi_message_queue_free(queue);
    furi_mutex_free(app->mutex);
    free(app);
    return 0;
}
