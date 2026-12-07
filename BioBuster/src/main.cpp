#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>

#include "Types.h"
#include "Renderer.h"
#include "Game.h"

#include <cstdlib>
#include <ctime>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "winmm.lib")

namespace {

bb::Renderer* g_renderer = nullptr;
bool g_running = true;
bool g_hasFocus = true;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CLOSE:
    case WM_DESTROY:
        g_running = false;
        PostQuitMessage(0);
        return 0;
    case WM_SETFOCUS:
        g_hasFocus = true;
        return 0;
    case WM_KILLFOCUS:
        g_hasFocus = false;
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        if (g_renderer) {
            RECT rc;
            GetClientRect(hwnd, &rc);
            int dstW = rc.right - rc.left;
            int dstH = rc.bottom - rc.top;

            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = bb::SCREEN_W;
            bmi.bmiHeader.biHeight = -bb::SCREEN_H; // Top-down DIB
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            StretchDIBits(hdc, 0, 0, dstW, dstH,
                          0, 0, bb::SCREEN_W, bb::SCREEN_H,
                          g_renderer->data(), &bmi, DIB_RGB_COLORS, SRCCOPY);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

bool keyDown(int vk) {
    return g_hasFocus && (GetAsyncKeyState(vk) & 0x8000) != 0;
}

} // namespace

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Improve Sleep(1) timer resolution for smooth 60 FPS pacing
    timeBeginPeriod(1);

    const wchar_t* CLASS_NAME = L"BioBusterWndClass";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = CLASS_NAME;
    RegisterClassExW(&wc);

    // 2x scaled window (960x540) with clean resize support
    RECT wr{0, 0, bb::SCREEN_W * 2, bb::SCREEN_H * 2};
    DWORD style = WS_OVERLAPPEDWINDOW;
    AdjustWindowRect(&wr, style, FALSE);

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"BIO-BUSTER // C++ Platformer Shooter",
        style, CW_USEDEFAULT, CW_USEDEFAULT,
        wr.right - wr.left, wr.bottom - wr.top,
        nullptr, nullptr, hInstance, nullptr);

    if (!hwnd) {
        timeEndPeriod(1);
        return 1;
    }

    bb::Renderer renderer;
    g_renderer = &renderer;

    bb::Game game;
    game.init();

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    LARGE_INTEGER freq, prevTime;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&prevTime);

    double accumulator = 0.0;
    bool prevJump = false;
    bool prevShoot = false;
    bool prevConfirm = false;
    bool prevPause = false;
    bool prevRestart = false;
    bool prevMute = false;

    while (g_running) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) g_running = false;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (!g_running) break;

        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        double elapsed = static_cast<double>(now.QuadPart - prevTime.QuadPart) / static_cast<double>(freq.QuadPart);
        prevTime = now;
        if (elapsed > 0.1) elapsed = 0.1;
        accumulator += elapsed;

        while (accumulator >= bb::FIXED_DT) {
            bb::InputState in;
            in.left = keyDown('A') || keyDown(VK_LEFT);
            in.right = keyDown('D') || keyDown(VK_RIGHT);
            in.up = keyDown('W') || keyDown(VK_UP);
            in.down = keyDown('S') || keyDown(VK_DOWN);

            bool jumpNow = keyDown('W') || keyDown(VK_UP) || keyDown(VK_SPACE) || keyDown('Z');
            bool shootNow = keyDown('J') || keyDown('X') || keyDown('F') || keyDown(VK_CONTROL);
            bool confirmNow = keyDown(VK_RETURN) || keyDown(VK_SPACE);
            bool pauseNow = keyDown('P') || keyDown(VK_ESCAPE);
            bool restartNow = keyDown('R');
            bool muteNow = keyDown('M');

            in.jump = jumpNow;
            in.jumpPressed = jumpNow && !prevJump;
            in.shoot = shootNow;
            in.shootPressed = shootNow && !prevShoot;
            in.shootReleased = !shootNow && prevShoot;
            in.confirmPressed = confirmNow && !prevConfirm;
            in.pausePressed = pauseNow && !prevPause;
            in.restartPressed = restartNow && !prevRestart;

            if (muteNow && !prevMute) {
                game.audio().setMuted(!game.audio().isMuted());
            }

            prevJump = jumpNow;
            prevShoot = shootNow;
            prevConfirm = confirmNow;
            prevPause = pauseNow;
            prevRestart = restartNow;
            prevMute = muteNow;

            game.update(bb::FIXED_DT, in);
            accumulator -= bb::FIXED_DT;
        }

        game.render(renderer);

        HDC hdc = GetDC(hwnd);
        RECT rc;
        GetClientRect(hwnd, &rc);
        int dstW = rc.right - rc.left;
        int dstH = rc.bottom - rc.top;
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = bb::SCREEN_W;
        bmi.bmiHeader.biHeight = -bb::SCREEN_H;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        StretchDIBits(hdc, 0, 0, dstW, dstH,
                      0, 0, bb::SCREEN_W, bb::SCREEN_H,
                      renderer.data(), &bmi, DIB_RGB_COLORS, SRCCOPY);
        ReleaseDC(hwnd, hdc);

        Sleep(1);
    }

    g_renderer = nullptr;
    timeEndPeriod(1);
    return 0;
}
