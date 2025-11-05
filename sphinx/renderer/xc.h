#ifndef XC_H
#define XC_H

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xft/Xft.h>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

namespace XC {
typedef struct {
    XEvent event;
    KeySym key;
} xevent;

typedef struct {
    const char* name;
    int size;
    XftFont* font;
} font_database_entry;

typedef struct {
    int screen;
    bool running;

    uint32_t font_hash;
    XColor win_color;
    XftFont* font;
    XftDraw* xftdraw;
    XftColor xftcolor_f;
    XftColor xftcolor_b;
    XSizeHints size;
    Window window;
    GC gc;

    font_database_entry font_database[500];
    Display* display;
    int font_entry_index;
} xwindow;

typedef struct {
    uint16_t r;
    uint16_t g;
    uint16_t b;
} xcolor;

static uint16_t xlen(const char* s)
{
    uint16_t len = 0;
    while (s[len] != 0)
        len++;
    return len;
}

static void dbg(const char* msg)
{
    asm ("int $0x80" : : "a"(4), "b"(1), "c"(msg), "d"(xlen(msg)));
    asm ("int $0x80" : : "a"(4), "b"(1), "c"("\n"), "d"(1));
}

static XftFont* open_font(xwindow* window, const char* font_name, int size, int weight, int slant)
{
    for (int i = 0; i < window->font_entry_index; i++) {
        if ((window->font_database[i].name == font_name) && (window->font_database[i].size == size))
            return window->font_database[i].font;
    }

    font_database_entry font_entry;
    font_entry.size = size;
    font_entry.name = font_name;
    font_entry.font = XftFontOpen(
        window->display,
        DefaultScreen(window->display),
        XFT_FAMILY, XftTypeString, font_name,
        XFT_PIXEL_SIZE, XftTypeInteger, size,
        XFT_WEIGHT, XftTypeInteger, weight,
        XFT_SLANT, XftTypeInteger, slant, NULL
    );

    window->font_database[window->font_entry_index] = font_entry;
    window->font_entry_index++;
    return font_entry.font;
}

static xwindow* create_window(int x, int y, int width, int height, const char* col, const char* title)
{
    xwindow* window = (xwindow*)malloc(sizeof(xwindow));
    window->font_entry_index = 0;
    window->font_hash = 0;

    /* assign geometry */
    window->size.x = x;
    window->size.y = y;
    window->size.width = width;
    window->size.height = height;
    window->size.flags = PPosition|PSize;

    /* create display & screen */
    window->display = XOpenDisplay(NULL);
    window->screen = DefaultScreen(window->display);

    /* create colors */
    Colormap cmap = DefaultColormap(window->display, DefaultScreen(window->display));
    XParseColor(window->display, cmap, col, &window->win_color);
    XAllocColor(window->display, cmap, &window->win_color);

    XRenderColor xrcolor;
    xrcolor.red = window->win_color.red;
    xrcolor.green = window->win_color.green;
    xrcolor.blue = window->win_color.blue;
    XftColorAllocValue(window->display, DefaultVisual(window->display, 0), DefaultColormap(window->display, 0), &xrcolor, &window->xftcolor_b);

    Visual* visual = DefaultVisual(window->display, window->screen);
    int depth  = DefaultDepth(window->display, window->screen);
    XSetWindowAttributes attr;
    attr.background_pixel = window->win_color.pixel;
    attr.border_pixel = window->win_color.pixel;
    attr.colormap = cmap;
    
    /* font */
    window->font = open_font(window, "Arial", 13, FC_WEIGHT_NORMAL, XFT_SLANT_ROMAN);

    /* create window */
    window->window = XCreateWindow(
        window->display, DefaultRootWindow(window->display),
        window->size.x, window->size.y,
        window->size.width, window->size.height,
        1, depth, InputOutput, visual, CWBackPixel, &attr
    );

    /* graphics context */
    window->gc = XCreateGC(window->display, window->window, 0, 0);
    /* XSetBackground(window->display, window->gc, window->win_color.pixel); */

    window->xftdraw = XftDrawCreate(window->display, window->window, DefaultVisual(window->display, 0), DefaultColormap(window->display, 0));

    /* window manager properties */
    XSetStandardProperties(window->display, window->window, "", "", None, 0, 0, &window->size);

    /* allow mouse input events */
    XSelectInput(window->display, window->window, ButtonPressMask|KeyPressMask|ExposureMask|StructureNotifyMask);

    XMapRaised(window->display, window->window);
    XStoreName(window->display, window->window, title);

    window->running = false;

    XSetLineAttributes(window->display, window->gc, 1, LineSolid, CapButt, JoinMiter);
    return window;
}

static void clear(xwindow* window)
{
    XClearWindow(window->display, window->window);
}

static void set_color(xwindow* window, const char* hex_code)
{
    XftColorFree(window->display, DefaultVisual(window->display, 0), DefaultColormap(window->display, 0), &window->xftcolor_f);

    XColor color;
    XParseColor(window->display, DefaultColormap(window->display, 0), hex_code, &color);

    XRenderColor xrcolor;
    xrcolor.red = color.red;
    xrcolor.green = color.green;
    xrcolor.blue = color.blue;
    xrcolor.alpha = 0xffff;

    XftColorAllocValue(window->display, DefaultVisual(window->display, 0), DefaultColormap(window->display, 0), &xrcolor, &window->xftcolor_f);
    XftDrawDestroy(window->xftdraw);
    window->xftdraw = XftDrawCreate(window->display, window->window, DefaultVisual(window->display, 0), DefaultColormap(window->display, 0));
    XFlush(window->display);
}

static uint32_t get_font_hash(const char* font_name, int size, int weight, int slant)
{
    uint32_t h;
    for (int i = 0; i < xlen(font_name); i++)
        h += (font_name[i] * i * size * weight) - slant;
    return h;
}

static void get_font_dimensions(xwindow* window, const char* text, const char* font_name, int size, int weight, int slant, int* width, int* height)
{
    XGlyphInfo ext;
    XftFont* font = open_font(window, font_name, size, weight, slant);
    XftTextExtentsUtf8(window->display, font, (FcChar8*)text, xlen(text), &ext);

    *width = ext.width;
    *height = font->height + ext.y;
    if (text[xlen(text) - 1] == ' ' || text[0] == ' ') {
        XftTextExtentsUtf8(window->display, font, (FcChar8*)"_", 1, &ext);
        *width += ext.width / 2;
    }
}

static void set_font(xwindow* window, const char* font_name, int size, int weight, int slant)
{
    uint32_t font_hash = get_font_hash(font_name, size, weight, slant);
    if (font_hash == window->font_hash)
        return;

    window->font_hash = font_hash;
    window->font = open_font(window, font_name, size, weight, slant);
    if (!window->font)
        dbg("could not load font");
    XFlush(window->display);
}

static void set_managed(xwindow* window, bool is_managed)
{
    XSetWindowAttributes set_attr;
    set_attr.override_redirect = !is_managed;
    XChangeWindowAttributes(window->display, window->window, CWOverrideRedirect, &set_attr);
    XMapWindow(window->display, window->window);
}

static int draw_text(xwindow* window, int x, int y, const char* text)
{
    int h = window->font->ascent + window->font->descent;
    XftDrawString8(window->xftdraw, &window->xftcolor_f, window->font, x, y + h, (XftChar8*)text, xlen(text));
    XFlush(window->display);
    return 0;
}

static void draw_rectangle(xwindow* window, int x, int y, int width, int height)
{
    XftDrawRect(window->xftdraw, &window->xftcolor_f, x, y, width, height);
    XFlush(window->display);
}

static void grab_focus(xwindow* window)
{
    Window focuswin;
    int revertwin;

    struct timespec ts = { .tv_sec = 0, .tv_nsec = 10000000  };
    for (int i = 0; i < 100; ++i) {
        XGetInputFocus(window->display, &focuswin, &revertwin);
        if (focuswin == window->window)
            return;
        XSetInputFocus(window->display, window->window, RevertToParent, CurrentTime);

        /* nanosleep */
        asm ("int $0x80" : : "a"(35), "b"(&ts));
    }
    dbg("cannot grab focus\n");
}

static void grab_keyboard(xwindow* window)
{
    struct timespec ts = { .tv_sec = 0, .tv_nsec = 10000000  };
    for (int i = 0; i < 1000; i++) {
        if (XGrabKeyboard(window->display, DefaultRootWindow(window->display), True, GrabModeAsync,
            GrabModeAsync, CurrentTime) == GrabSuccess)
            return;

        /* nanosleep */
        asm ("int $0x80" : : "a"(35), "b"(&ts));
    }
    dbg("cannot grab keyboard\n");
}

static bool is_key_pressed(xevent event, KeySym key)
{
    switch (event.event.type) {
    case KeyPress:
        /* translate key event */
        XLookupString((XKeyEvent*)&event.event, NULL, 0, &event.key, 0);

        if (event.key == key /*XK_Escape*/)
            return true;
        break;
    }
    return false;
}

static xevent next_event(xwindow* window)
{
    xevent event;
    XNextEvent(window->display, &event.event);
    return event;
}

static int destroy(xwindow* window)
{
    for (int i = 0; i < window->font_entry_index; i++)
        XftFontClose(window->display, window->font_database[i].font);

    /* free canvas & fonts */
    XftDrawDestroy(window->xftdraw);

    /* free colors */
    XFreeColors(window->display, DefaultColormap(window->display, 0), &window->win_color.pixel, 1, 0);
    XftColorFree(window->display, DefaultVisual(window->display, 0), DefaultColormap(window->display, 0), &window->xftcolor_f);
    XftColorFree(window->display, DefaultVisual(window->display, 0), DefaultColormap(window->display, 0), &window->xftcolor_b);

    /* free GC, window & display */
    XFreeGC(window->display, window->gc);
    XDestroyWindow(window->display, window->window);
    XCloseDisplay(window->display);
    free(window);

    return 0;
}
}

#endif
