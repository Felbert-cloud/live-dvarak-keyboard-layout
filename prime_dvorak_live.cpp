#include <windows.h>

#include <cwctype>
#include <iostream>
#include <unordered_map>

struct Mapping {
    wchar_t normal;
    wchar_t shifted;
    bool is_letter;
};

namespace {
HHOOK g_hook = nullptr;
std::unordered_map<DWORD, Mapping> g_map;

void send_unicode_char(wchar_t ch) {
    INPUT inputs[2]{};

    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wScan = ch;
    inputs[0].ki.dwFlags = KEYEVENTF_UNICODE;

    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wScan = ch;
    inputs[1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;

    SendInput(2, inputs, sizeof(INPUT));
}

bool modifiers_active() {
    const bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    const bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
    const bool lwin = (GetAsyncKeyState(VK_LWIN) & 0x8000) != 0;
    const bool rwin = (GetAsyncKeyState(VK_RWIN) & 0x8000) != 0;
    return ctrl || alt || lwin || rwin;
}

wchar_t resolve_output(const Mapping& mapping) {
    const bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    if (mapping.is_letter) {
        const bool caps = (GetKeyState(VK_CAPITAL) & 0x0001) != 0;
        const bool uppercase = shift != caps;
        return uppercase ? std::towupper(mapping.normal) : std::towlower(mapping.normal);
    }

    return shift ? mapping.shifted : mapping.normal;
}

LRESULT CALLBACK hook_proc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION) {
        return CallNextHookEx(g_hook, nCode, wParam, lParam);
    }

    auto* key = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
    if (!key) {
        return CallNextHookEx(g_hook, nCode, wParam, lParam);
    }

    if ((key->flags & LLKHF_INJECTED) != 0) {
        return CallNextHookEx(g_hook, nCode, wParam, lParam);
    }

    const bool key_down = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
    const bool key_up = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);
    if (!key_down && !key_up) {
        return CallNextHookEx(g_hook, nCode, wParam, lParam);
    }

    if (modifiers_active()) {
        return CallNextHookEx(g_hook, nCode, wParam, lParam);
    }

    const auto it = g_map.find(key->scanCode);
    if (it == g_map.end()) {
        return CallNextHookEx(g_hook, nCode, wParam, lParam);
    }

    if (key_down) {
        send_unicode_char(resolve_output(it->second));
    }

    return 1;
}

BOOL WINAPI console_handler(DWORD signal) {
    switch (signal) {
        case CTRL_C_EVENT:
        case CTRL_BREAK_EVENT:
        case CTRL_CLOSE_EVENT:
        case CTRL_LOGOFF_EVENT:
        case CTRL_SHUTDOWN_EVENT:
            PostQuitMessage(0);
            return TRUE;
        default:
            return FALSE;
    }
}

void init_mapping() {
    g_map.reserve(64);

    g_map[0x29] = {L'$', L'~', false};

    g_map[0x02] = {L'+', L'1', false};
    g_map[0x03] = {L'[', L'2', false};
    g_map[0x04] = {L'{', L'3', false};
    g_map[0x05] = {L'(', L'4', false};
    g_map[0x06] = {L'&', L'5', false};
    g_map[0x07] = {L'=', L'6', false};
    g_map[0x08] = {L')', L'7', false};
    g_map[0x09] = {L'}', L'8', false};
    g_map[0x0A] = {L']', L'9', false};
    g_map[0x0B] = {L'*', L'0', false};
    g_map[0x0C] = {L'!', L'%', false};
    g_map[0x0D] = {L'|', L'`', false};

    g_map[0x10] = {L';', L':', false};
    g_map[0x11] = {L',', L'<', false};
    g_map[0x12] = {L'.', L'>', false};
    g_map[0x13] = {L'p', L'P', true};
    g_map[0x14] = {L'y', L'Y', true};
    g_map[0x15] = {L'f', L'F', true};
    g_map[0x16] = {L'g', L'G', true};
    g_map[0x17] = {L'c', L'C', true};
    g_map[0x18] = {L'r', L'R', true};
    g_map[0x19] = {L'l', L'L', true};
    g_map[0x1A] = {L'/', L'?', false};
    g_map[0x1B] = {L'@', L'^', false};

    g_map[0x1E] = {L'a', L'A', true};
    g_map[0x1F] = {L'o', L'O', true};
    g_map[0x20] = {L'e', L'E', true};
    g_map[0x21] = {L'u', L'U', true};
    g_map[0x22] = {L'i', L'I', true};
    g_map[0x23] = {L'd', L'D', true};
    g_map[0x24] = {L'h', L'H', true};
    g_map[0x25] = {L't', L'T', true};
    g_map[0x26] = {L'n', L'N', true};
    g_map[0x27] = {L's', L'S', true};
    g_map[0x28] = {L'-', L'_', false};

    g_map[0x2C] = {L'\'', L'"', false};
    g_map[0x2D] = {L'q', L'Q', true};
    g_map[0x2E] = {L'j', L'J', true};
    g_map[0x2F] = {L'k', L'K', true};
    g_map[0x30] = {L'x', L'X', true};
    g_map[0x31] = {L'b', L'B', true};
    g_map[0x32] = {L'm', L'M', true};
    g_map[0x33] = {L'w', L'W', true};
    g_map[0x34] = {L'v', L'V', true};
    g_map[0x35] = {L'z', L'Z', true};

    g_map[0x2B] = {L'\\', L'#', false};
}
}  // namespace

int main() {
    init_mapping();

    SetConsoleCtrlHandler(console_handler, TRUE);
    g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, hook_proc, GetModuleHandleW(nullptr), 0);
    if (!g_hook) {
        std::cerr << "Failed to install keyboard hook.\n";
        return 1;
    }

    std::cout << "Prime real-prog-dvorak is active while this window is open.\n";
    std::cout << "Close this window or press Ctrl+C to return to QWERTY.\n";

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    return 0;
}
