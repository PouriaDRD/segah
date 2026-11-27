#pragma once

#include <windows.h>

#include <d2d1_1.h>
#include <dcomp.h>
#include <dxgi1_3.h>
#include <wrl/client.h>

#include "graphics_device.hpp"

namespace segah {

// One window's piece of the shared GPU device: its own Direct2D device
// context, composition swap chain, visual and effect group. Windows bind it
// to their HWND once and then only resize the surface and draw through the
// context.
class CompositionSurface {
public:
    CompositionSurface() = default;
    ~CompositionSurface();

    CompositionSurface(const CompositionSurface&) = delete;
    CompositionSurface& operator=(const CompositionSurface&) = delete;

    bool Initialize(GraphicsDevice& device);
    void Shutdown();

    // Creates the DirectComposition target on hwnd, roots it at this
    // surface's visual and commits. Call once per window.
    bool BindWindow(HWND window);
    void UnbindWindow();

    // Resizes the swap chain and render target bitmap when the card changes
    // size. Cheap no-op when the size is unchanged.
    bool EnsureSurface(int width, int height);

    ID2D1DeviceContext* Context() const { return context_.Get(); }
    IDCompositionVisual* Visual() const { return visual_.Get(); }
    IDCompositionEffectGroup* Effects() const { return effectGroup_.Get(); }

    // Presents the rendered frame and commits the composition tree.
    bool Present();

private:
    GraphicsDevice* device_ = nullptr;
    Microsoft::WRL::ComPtr<ID2D1DeviceContext> context_;
    Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain_;
    Microsoft::WRL::ComPtr<ID2D1Bitmap1> targetBitmap_;
    Microsoft::WRL::ComPtr<IDCompositionVisual> visual_;
    Microsoft::WRL::ComPtr<IDCompositionEffectGroup> effectGroup_;
    Microsoft::WRL::ComPtr<IDCompositionTarget> target_;
    int surfaceWidth_ = 0;
    int surfaceHeight_ = 0;
};

}  // namespace segah
