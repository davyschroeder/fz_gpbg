/* A small stand-in for the Flipper Zero API: enough to run the game on a PC, in tests.
   The app's own main loop runs too: every wait for a message gives one timer tick (a 30th of a second passes),
   and after FZSIM_FRAMES ticks (default 300) a long press on Back closes the app. FZSIM_KEYS=1 presses random keys.
   Files the app keeps in its data folder go to the folder FZSIM_DATA (default /tmp/fzsim-data). */
#include <furi.h>
#include <gui/gui.h>
#include <notification/notification_messages.h>
#include <storage/storage.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct FuriMutex {
    int locked;
};
struct FuriMessageQueue {
    uint32_t size, count, len;
    uint8_t* data;
};
struct FuriTimer {
    FuriTimerCallback cb;
    void* ctx;
    int running;
};
struct ViewPort {
    ViewPortDrawCallback draw;
    void* draw_ctx;
    ViewPortInputCallback input;
    void* input_ctx;
};
struct Canvas {
    uint8_t px[128 * 64];
    int drawn;
};
struct File {
    FILE* f;
};

static uint32_t now_ms;
static struct FuriTimer* the_timer;
static struct ViewPort* the_port;
static struct Canvas canvas;
static uint32_t frames, key_rng = 12345;
int fzsim_sounds, fzsim_draws;

FuriMutex* furi_mutex_alloc(FuriMutexType type) {
    UNUSED(type);
    return calloc(1, sizeof(struct FuriMutex));
}
void furi_mutex_free(FuriMutex* m) {
    free(m);
}
FuriStatus furi_mutex_acquire(FuriMutex* m, uint32_t timeout) {
    UNUSED(timeout);
    if(m->locked) {
        fprintf(stderr, "fzsim: mutex taken twice\n");
        exit(2);
    }
    m->locked = 1;
    return FuriStatusOk;
}
FuriStatus furi_mutex_release(FuriMutex* m) {
    m->locked = 0;
    return FuriStatusOk;
}
FuriMessageQueue* furi_message_queue_alloc(uint32_t count, uint32_t size) {
    FuriMessageQueue* q = calloc(1, sizeof(*q));
    q->size = size;
    q->count = count;
    q->data = calloc(count, size);
    return q;
}
void furi_message_queue_free(FuriMessageQueue* q) {
    free(q->data);
    free(q);
}
FuriStatus furi_message_queue_put(FuriMessageQueue* q, const void* msg, uint32_t timeout) {
    UNUSED(timeout);
    if(q->len >= q->count) return FuriStatusErrorTimeout;
    memcpy(q->data + q->len * q->size, msg, q->size);
    q->len++;
    return FuriStatusOk;
}
static void send_key(InputKey key, InputType type) {
    InputEvent e = {0, key, type};
    if(the_port && the_port->input) the_port->input(&e, the_port->input_ctx);
}
FuriStatus furi_message_queue_get(FuriMessageQueue* q, void* msg, uint32_t timeout) {
    UNUSED(timeout);
    if(q->len == 0) { /* nothing waiting: time passes, the timer fires, and now and then a key is pressed */
        const char* lim = getenv("FZSIM_FRAMES");
        uint32_t limit = lim ? (uint32_t)atoi(lim) : 300;
        now_ms += 1000 / 30;
        frames++;
        if(the_timer && the_timer->running) the_timer->cb(the_timer->ctx);
        if(getenv("FZSIM_KEYS") && frames % 3 == 0) {
            key_rng = key_rng * 1664525u + 1013904223u;
            InputKey k = (InputKey)((key_rng >> 16) % 6);
            static int down[6];
            if(k == InputKeyBack) {
                if((key_rng >> 8) % 8 == 0) send_key(k, InputTypeShort);
            } else {
                send_key(k, down[k] ? InputTypeRelease : InputTypePress);
                down[k] = !down[k];
            }
        }
        if(frames >= limit) send_key(InputKeyBack, InputTypeLong);
    }
    if(q->len == 0) return FuriStatusErrorTimeout;
    memcpy(msg, q->data, q->size);
    q->len--;
    memmove(q->data, q->data + q->size, q->len * q->size);
    return FuriStatusOk;
}
FuriTimer* furi_timer_alloc(FuriTimerCallback cb, FuriTimerType type, void* context) {
    UNUSED(type);
    FuriTimer* t = calloc(1, sizeof(*t));
    t->cb = cb;
    t->ctx = context;
    the_timer = t;
    return t;
}
void furi_timer_free(FuriTimer* t) {
    if(the_timer == t) the_timer = NULL;
    free(t);
}
FuriStatus furi_timer_start(FuriTimer* t, uint32_t ticks) {
    UNUSED(ticks);
    t->running = 1;
    return FuriStatusOk;
}
FuriStatus furi_timer_stop(FuriTimer* t) {
    t->running = 0;
    return FuriStatusOk;
}
uint32_t furi_get_tick(void) {
    return now_ms;
}
uint32_t furi_kernel_get_tick_frequency(void) {
    return 1000;
}
void* furi_record_open(const char* name) {
    static int records[3];
    return name[0] == 'g' ? &records[0] : name[0] == 's' ? &records[1] : &records[2];
}
void furi_record_close(const char* name) {
    UNUSED(name);
}

void notification_message(NotificationApp* app, const NotificationSequence* sequence) {
    UNUSED(app);
    if(!sequence) {
        fprintf(stderr, "fzsim: a sound without notes\n");
        exit(2);
    }
    fzsim_sounds++;
}

void canvas_clear(Canvas* c) {
    memset(c->px, 0, sizeof(c->px));
}
void canvas_set_color(Canvas* c, Color color) {
    UNUSED(c);
    UNUSED(color);
}
void canvas_draw_xbm(Canvas* c, int32_t x, int32_t y, size_t w, size_t h, const uint8_t* bitmap) {
    if(x < 0 || y < 0 || x + (int32_t)w > 128 || y + (int32_t)h > 64) {
        fprintf(stderr, "fzsim: canvas_draw_xbm leaves the screen: %d,%d %ux%u\n", (int)x, (int)y, (unsigned)w, (unsigned)h);
        exit(2);
    }
    size_t rb = (w + 7) / 8;
    for(size_t j = 0; j < h; j++)
        for(size_t i = 0; i < w; i++)
            if(bitmap[j * rb + i / 8] & (1 << (i & 7))) c->px[(y + (int32_t)j) * 128 + x + (int32_t)i] = 1;
    c->drawn++;
}
ViewPort* view_port_alloc(void) {
    the_port = calloc(1, sizeof(struct ViewPort));
    return the_port;
}
void view_port_free(ViewPort* vp) {
    if(the_port == vp) the_port = NULL;
    free(vp);
}
void view_port_draw_callback_set(ViewPort* vp, ViewPortDrawCallback cb, void* context) {
    vp->draw = cb;
    vp->draw_ctx = context;
}
void view_port_input_callback_set(ViewPort* vp, ViewPortInputCallback cb, void* context) {
    vp->input = cb;
    vp->input_ctx = context;
}
void view_port_update(ViewPort* vp) {
    if(vp->draw) vp->draw(&canvas, vp->draw_ctx);
    fzsim_draws++;
}
void gui_add_view_port(Gui* gui, ViewPort* vp, GuiLayer layer) {
    UNUSED(gui);
    UNUSED(vp);
    UNUSED(layer);
}
void gui_remove_view_port(Gui* gui, ViewPort* vp) {
    UNUSED(gui);
    UNUSED(vp);
}

static void data_path(char* out, size_t n, const char* path) {
    const char* dir = getenv("FZSIM_DATA");
    const char* name = strrchr(path, '/');
    snprintf(out, n, "%s/%s", dir ? dir : "/tmp/fzsim-data", name ? name + 1 : path);
}
File* storage_file_alloc(Storage* s) {
    UNUSED(s);
    return calloc(1, sizeof(struct File));
}
void storage_file_free(File* f) {
    if(f->f) fclose(f->f);
    free(f);
}
bool storage_file_open(File* f, const char* path, FS_AccessMode access, FS_OpenMode open) {
    char p[512];
    UNUSED(open);
    data_path(p, sizeof(p), path);
    f->f = fopen(p, access == FSAM_READ ? "rb" : "wb");
    return f->f != NULL;
}
bool storage_file_close(File* f) {
    if(f->f) fclose(f->f);
    f->f = NULL;
    return true;
}
size_t storage_file_read(File* f, void* buf, size_t n) {
    return f->f ? fread(buf, 1, n, f->f) : 0;
}
size_t storage_file_write(File* f, const void* buf, size_t n) {
    return f->f ? fwrite(buf, 1, n, f->f) : 0;
}
