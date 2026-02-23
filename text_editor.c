#include <X11/Xlib.h> // Every Xlib program must include this
#include <X11/keysym.h>
#include <assert.h>
#include <unistd.h> 
#include <stdio.h>

struct TextWindow 
{
    int window_x;
    int window_y;
    int font_size;
};

int main(int argc, char *argv[])
{
    // Assign window values
    struct TextWindow tw;
    tw.window_x = 600;
    tw.window_y = 400;
    tw.font_size = 12;

    // Open said window
    Display *dpy = XOpenDisplay(NULL);
    assert(dpy);

    // get default colors
    int black = BlackPixel(dpy, 0);
    int white = WhitePixel(dpy, 0);

    // Create window
    Window w = XCreateSimpleWindow(dpy, DefaultRootWindow(dpy), 0, 0, tw.window_x, tw.window_y, 0, black, black);

    // Set masks for the window
    long event_mask = KeyPressMask | ResizeRedirectMask | StructureNotifyMask;
    XSelectInput(dpy, w, event_mask);

    // have the window appear
    XMapWindow(dpy, w);

    // Create a graphics context
    GC gc = XCreateGC(dpy, w, 0, NULL);

    // Tell GC we draw using white color
    XSetForeground(dpy, gc, white);
    
    // Wait for MapNotify event
    for (;;) 
    {
        XEvent e;
        XNextEvent(dpy, &e);
        if (e.type == MapNotify)
            break;
    }

    for (;;)
    {
        XEvent e;
        XNextEvent(dpy, &e);
        if (e.type == KeyPress)
        {
            if (e.xkey.keycode == 24) break;
        }
    }

    // Send "DrawLine" request to the server 
    XFlush(dpy);

    // close window
    XCloseDisplay(dpy);    


    return 0;
}