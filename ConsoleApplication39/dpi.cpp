// dpi.cpp
#include "dpi.h"
#include <windows.h>
#include <shellscalingapi.h>
#pragma comment(lib, "Shcore.lib")

float dpiScaleX = 1.5f;
float dpiScaleY = 1.5f;

void InitDPI()
{
    //SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE);

    HDC screen = GetDC(NULL);
    int dpiX = GetDeviceCaps(screen, LOGPIXELSX);
    int dpiY = GetDeviceCaps(screen, LOGPIXELSY);
    ReleaseDC(NULL, screen);

    dpiScaleX = dpiX / 96.0f;
    dpiScaleY = dpiY / 96.0f;
}
