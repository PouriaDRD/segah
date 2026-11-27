#pragma once

#include <windows.h>

namespace Gdiplus {
class Bitmap;
class Font;
class PrivateFontCollection;
}  // namespace Gdiplus

// Borderless, per-pixel-alpha splash card for the installer. It fades in,
// follows a 0..1 progress target posted from the worker thread, then fades
// out and destroys itself.
class SplashWindow {
public:
    SplashWindow() = default;
    ~SplashWindow();

    SplashWindow(const SplashWindow&) = delete;
    SplashWindow& operator=(const SplashWindow&) = delete;

    bool Create(HINSTANCE instance);
    void Destroy();

    // Thread-safe: posts the new target to the UI thread.
    void SetTargetProgress(float progress);
    // Thread-safe: begins the fade-out and destroys the window afterwards.
    void Finish();

private:
    enum class State { FadeIn, Running, FadeOut };

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

    void InitializeResources();
    void ShutdownResources();
    void Paint();
    void UpdateWindowImage();

    HINSTANCE instance_ = nullptr;
    HWND hwnd_ = nullptr;
    State state_ = State::FadeIn;
    float alpha_ = 0.0F;
    float targetProgress_ = 0.0F;
    float displayProgress_ = 0.0F;
    float scale_ = 1.0F;
    ULONGLONG lastTick_ = 0;

    ULONG_PTR gdiplusToken_ = 0;
    HDC memdc_ = nullptr;
    HBITMAP dib_ = nullptr;
    HBITMAP oldBitmap_ = nullptr;
    void* dibBits_ = nullptr;
    int pixelWidth_ = 0;
    int pixelHeight_ = 0;
    Gdiplus::Bitmap* splashIcon_ = nullptr;
    HFONT titleHfont_ = nullptr;
    HFONT subtitleHfont_ = nullptr;

    void* fontData_ = nullptr;
    Gdiplus::PrivateFontCollection* fontCollection_ = nullptr;
    Gdiplus::Font* titleFont_ = nullptr;
    Gdiplus::Font* subtitleFont_ = nullptr;
};
