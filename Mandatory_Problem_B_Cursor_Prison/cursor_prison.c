#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define HOTKEY_ID 1
#define PUSH_INWARD 10

int main(int argc, char *argv[]) {
    const char *target_app = (argc > 1) ? argv[1] : "Notepad";

    if (!RegisterHotKey(NULL, HOTKEY_ID, MOD_CONTROL | MOD_SHIFT, 'Q')) {
        printf("[ERROR] Failed to register Ctrl+Shift+Q (Error %lu).\n", GetLastError());
        return 1;
    }

    int screen_w = GetSystemMetrics(SM_CXSCREEN);
    int screen_h = GetSystemMetrics(SM_CYSCREEN);

    RECT box;
    box.left   = screen_w / 4;
    box.right  = (screen_w * 3) / 4;
    box.top    = screen_h / 4;
    box.bottom = (screen_h * 3) / 4;

    printf("=== Screen Edge Cursor Prison Active ===\n");
    printf("Target Window Substring : %s\n", target_app);
    printf("Primary Screen          : %d x %d\n", screen_w, screen_h);
    printf("Safe Zone (50%% Box)     : Left=%ld, Top=%ld, Right=%ld, Bottom=%ld\n",
           box.left, box.top, box.right, box.bottom);
    printf("Press Ctrl + Shift + Q at any time to unlock cursor and exit.\n");

    bool confined = false;
    MSG msg;

    while (true) {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_HOTKEY && msg.wParam == HOTKEY_ID) {
                goto cleanup;
            }
        }

        HWND fg = GetForegroundWindow();
        char title[256] = {0};
        if (fg != NULL) {
            GetWindowTextA(fg, title, sizeof(title));
        }

        if (strstr(title, target_app) != NULL) {
            if (!confined) {
                ClipCursor(&box);
                confined = true;
                printf("[LOCKED] Target focused: \"%s\"\n", title);
            }

            POINT pt;
            if (GetCursorPos(&pt)) {
                int nx = pt.x;
                int ny = pt.y;
                bool pushed = false;

                if (pt.x <= box.left)           { nx = box.left + PUSH_INWARD;       pushed = true; }
                else if (pt.x >= box.right - 1) { nx = box.right - 1 - PUSH_INWARD;  pushed = true; }

                if (pt.y <= box.top)            { ny = box.top + PUSH_INWARD;        pushed = true; }
                else if (pt.y >= box.bottom - 1){ ny = box.bottom - 1 - PUSH_INWARD; pushed = true; }

                if (pushed) {
                    SetCursorPos(nx, ny);
                }
            }
        } else {
            if (confined) {
                ClipCursor(NULL);
                confined = false;
                printf("[UNLOCKED] Focus moved to: \"%s\"\n", title);
            }
        }

        Sleep(10);
    }

cleanup:
    ClipCursor(NULL);
    UnregisterHotKey(NULL, HOTKEY_ID);
    printf("\n[EXIT] Emergency hotkey Ctrl+Shift+Q pressed. Cursor unlocked cleanly.\n");
    return 0;
}