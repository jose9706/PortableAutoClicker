#include "osx_utils.h"

#ifdef __APPLE__
#include <ApplicationServices/ApplicationServices.h>
#include <unistd.h>
#endif

#ifdef __APPLE__
void PlatformSleep(int ms)
{
    usleep(ms * 1000);
}

void SimulateMouseClick()
{
    CGEventRef click_down = CGEventCreateMouseEvent(
        NULL, kCGEventLeftMouseDown, CGEventGetLocation(CGEventCreate(NULL)), kCGMouseButtonLeft);

    CGEventRef click_up = CGEventCreateMouseEvent(
        NULL, kCGEventLeftMouseUp, CGEventGetLocation(CGEventCreate(NULL)), kCGMouseButtonLeft);

    CGEventPost(kCGHIDEventTap, click_down);
    CGEventPost(kCGHIDEventTap, click_up);

    CFRelease(click_down);
    CFRelease(click_up);
}
#endif
