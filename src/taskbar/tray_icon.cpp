#include "tray_icon.hpp"

#include <cwchar>

#include "app_messages.hpp"

namespace segah {

TrayIcon::~TrayIcon() {
    Remove();
}

bool TrayIcon::Add(HWND owner, HICON icon, const std::wstring& tooltip) {
    if (owner == nullptr || icon == nullptr) {
        return false;
    }

    if (added_) {
        Shell_NotifyIconW(NIM_DELETE, &data_);
        added_ = false;
    }

    data_ = {};
    data_.cbSize = sizeof(data_);
    data_.hWnd = owner;
    data_.uID = 1;
    // NIF_SHOWTIP keeps the standard tooltip alive under NOTIFYICON_VERSION_4,
    // which otherwise suppresses it in favour of an app-drawn one.
    data_.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    data_.uCallbackMessage = kTrayCallbackMessage;
    data_.hIcon = icon;
    wcsncpy_s(data_.szTip, tooltip.c_str(), _TRUNCATE);

    if (Shell_NotifyIconW(NIM_ADD, &data_) == 0) {
        return false;
    }

    added_ = true;
    data_.uVersion = NOTIFYICON_VERSION_4;
    Shell_NotifyIconW(NIM_SETVERSION, &data_);
    return true;
}

void TrayIcon::Remove() {
    if (!added_) {
        return;
    }
    Shell_NotifyIconW(NIM_DELETE, &data_);
    added_ = false;
}

}  // namespace segah
