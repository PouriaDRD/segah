#include "d2d_paint.hpp"

namespace segah {

Microsoft::WRL::ComPtr<ID2D1LinearGradientBrush> CreateCardBrush(ID2D1DeviceContext* context,
                                                                 const D2D1_RECT_F& bodyRect) {
    Microsoft::WRL::ComPtr<ID2D1LinearGradientBrush> brush;
    if (context == nullptr) {
        return brush;
    }
    const D2D1_GRADIENT_STOP stops[] = {
        {0.0F, Color(255, 253, 248)},
        {1.0F, Color(246, 240, 229)},
    };
    Microsoft::WRL::ComPtr<ID2D1GradientStopCollection> stopCollection;
    if (FAILED(context->CreateGradientStopCollection(stops, 2, D2D1_GAMMA_2_2,
                                                     D2D1_EXTEND_MODE_CLAMP,
                                                     stopCollection.ReleaseAndGetAddressOf())) ||
        FAILED(context->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(D2D1::Point2F(bodyRect.left, bodyRect.top),
                                                D2D1::Point2F(bodyRect.left, bodyRect.bottom)),
            stopCollection.Get(), brush.ReleaseAndGetAddressOf()))) {
        brush.Reset();
    }
    return brush;
}

}  // namespace segah
