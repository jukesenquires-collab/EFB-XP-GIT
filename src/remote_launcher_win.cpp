#include <windows.h>
#include <shellapi.h>

#include "remote_endpoint.h"

namespace {

constexpr int kAddress = 1001;
constexpr int kOpen = 1002;
HWND g_address = nullptr;
HINSTANCE g_instance = nullptr;

std::string narrow(const wchar_t* text) {
    const int size = WideCharToMultiByte(CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);
    if (size <= 1) return {};
    std::string value(static_cast<std::size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text, -1, &value[0], size, nullptr, nullptr);
    value.resize(static_cast<std::size_t>(size - 1));
    return value;
}

std::wstring widen(const std::string& text) {
    const int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    if (size <= 1) return {};
    std::wstring value(static_cast<std::size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &value[0], size);
    value.resize(static_cast<std::size_t>(size - 1));
    return value;
}

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {
        CreateWindowExW(0, L"STATIC",
            L"Enter the private-network address shown in X-Plane > Settings > Local Connect:",
            WS_CHILD | WS_VISIBLE, 22, 22, 440, 26, window, nullptr, g_instance, nullptr);
        g_address = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, 22, 58, 440, 32, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kAddress)), g_instance, nullptr);
        CreateWindowExW(0, L"STATIC", L"Example: https://192.168.1.20:8443",
            WS_CHILD | WS_VISIBLE, 22, 98, 440, 24, window, nullptr, g_instance, nullptr);
        CreateWindowExW(0, L"BUTTON", L"Open full tablet",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 322, 138, 140, 36, window,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kOpen)), g_instance, nullptr);
        SetFocus(g_address);
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == kOpen) {
        wchar_t entered[128] = {};
        GetWindowTextW(g_address, entered, static_cast<int>(sizeof entered / sizeof entered[0]));
        std::string url;
        if (!xpt::remote::tabletUrl(narrow(entered), url)) {
            MessageBoxW(window,
                L"Enter the EFB-XP Local Connect HTTPS address using a private IPv4 address, for example 192.168.1.20:8443.",
                L"Invalid Local Connect address", MB_OK | MB_ICONWARNING);
            return 0;
        }
        const std::wstring target = widen(url);
        const HINSTANCE result = ShellExecuteW(window, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(result) <= 32) {
            MessageBoxW(window, L"Windows could not open your default web browser.",
                L"Could not open EFB-XP Remote", MB_OK | MB_ICONERROR);
            return 0;
        }
        DestroyWindow(window);
        return 0;
    }
    if (message == WM_CLOSE) { DestroyWindow(window); return 0; }
    if (message == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(window, message, wParam, lParam);
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    g_instance = instance;
    const wchar_t* className = L"EFBXPRemoteLauncher";
    WNDCLASSW wc = {};
    wc.lpfnWndProc = windowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = className;
    if (!RegisterClassW(&wc)) return 1;
    HWND window = CreateWindowExW(0, className, L"EFB-XP Remote Tablet",
        WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, CW_USEDEFAULT, CW_USEDEFAULT, 500, 230,
        nullptr, nullptr, instance, nullptr);
    if (!window) return 1;
    ShowWindow(window, show);
    UpdateWindow(window);
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
