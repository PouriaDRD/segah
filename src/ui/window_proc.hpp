#pragma once

#include <windows.h>

namespace segah {

// Shared GWLP_USERDATA window-procedure dispatch: stores the owning object on
// WM_NCCREATE and forwards every other message to its HandleMessage. Each
// window class keeps a one-line static WindowProc that calls this.
template <typename T>
LRESULT WindowProcDispatch(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
                           LRESULT (T::*handle)(HWND, UINT, WPARAM, LPARAM)) {
    T* self = reinterpret_cast<T*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        auto const* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        self = static_cast<T*>(create->lpCreateParams);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (self != nullptr) {
        return (self->*handle)(window, message, wParam, lParam);
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

}  // namespace segah
