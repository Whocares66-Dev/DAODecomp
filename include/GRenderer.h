#pragma once

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int unk4;
    void* unk8;
    int unkC;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GRenderer : public GRefCountBase<GRenderer> {
public:
    virtual void GetRenderCaps() = 0;
    virtual void CreateTexture() = 0;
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



