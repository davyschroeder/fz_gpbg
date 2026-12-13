#pragma once
#include <furi.h>
#include <input/input.h>
#define RECORD_GUI "gui"
typedef struct Canvas Canvas;
typedef struct ViewPort ViewPort;
typedef struct Gui Gui;
typedef enum { ColorWhite = 0x00, ColorBlack = 0x01, ColorXOR = 0x02 } Color;
typedef enum { GuiLayerDesktop, GuiLayerWindow, GuiLayerStatusBarLeft, GuiLayerStatusBarRight, GuiLayerFullscreen, GuiLayerMAX } GuiLayer;
typedef void (*ViewPortDrawCallback)(Canvas* canvas, void* context);
typedef void (*ViewPortInputCallback)(InputEvent* event, void* context);
void canvas_clear(Canvas* c);
void canvas_set_color(Canvas* c, Color color);
void canvas_draw_xbm(Canvas* c, int32_t x, int32_t y, size_t w, size_t h, const uint8_t* bitmap);
ViewPort* view_port_alloc(void);
void view_port_free(ViewPort* vp);
void view_port_draw_callback_set(ViewPort* vp, ViewPortDrawCallback cb, void* context);
void view_port_input_callback_set(ViewPort* vp, ViewPortInputCallback cb, void* context);
void view_port_update(ViewPort* vp);
void gui_add_view_port(Gui* gui, ViewPort* vp, GuiLayer layer);
void gui_remove_view_port(Gui* gui, ViewPort* vp);
