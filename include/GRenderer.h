#pragma once
#include "GRefCountBase.h"

struct RenderCaps;
class GTexture;
class Color;

class GRenderer : public GRefCountBase<GRenderer> {
public:
    class Cxform {
    public:
        float data[8];
        Cxform() throw();
        Color Transform(unsigned int color);
    };
    class EventHandler {
    public:
        virtual ~EventHandler() {}
        virtual void vf04(GRenderer* renderer, int event) {}
        EventHandler* DeletingDestructor(unsigned char flags);
    };

    virtual void GetRenderCaps(RenderCaps*) = 0;
    virtual GTexture* CreateTexture() = 0;
    virtual void BeginFrame();
    virtual void vf10();
    virtual void BeginDisplay(unsigned int, void*, float, float, float, float) = 0;
    virtual void EndDisplay() = 0;
    virtual void SetMatrix(const float*) = 0;
    virtual void SetUserMatrix(const float*) = 0;
    virtual void SetCxform(const float*) = 0;
    virtual void PushBlendMode(int) = 0;
    virtual void PopBlendMode() = 0;
    virtual void vf30();
    virtual void vf34();
    virtual void SetVertexData() = 0;
    virtual void SetIndexData() = 0;
    virtual void ReleaseCachedData() = 0;
    virtual void DrawIndexedTriList(int, int, int, int, int) = 0;
    virtual void DrawLineStrip(int, int) = 0;
    virtual void LineStyleDisable() = 0;
    virtual void LineStyleColor(unsigned int) = 0;
    virtual void FillStyleDisable() = 0;
    virtual void FillStyleColor(unsigned int) = 0;
    virtual void FillStyleBitmap(const void*) = 0;
    virtual void FillStyleGouraud(int, void*, void*, void*) = 0;
    virtual void DrawBitmaps() = 0;
    virtual void BeginSubmitMask() = 0;
    virtual void EndSubmitMask() = 0;
    virtual void DisableMask() = 0;
    virtual void GetRenderStats() = 0;
    virtual void vf78() = 0;
    virtual void vf7C();
    virtual void vf80();
    virtual ~GRenderer();
};



