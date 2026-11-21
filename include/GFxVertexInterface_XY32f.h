#pragma once

class GFxVertexInterface {
public:
    virtual ~GFxVertexInterface() {}
    virtual void vfunction2(float*, float, float, float);
    virtual void vfunction3(float*, float, float);
    virtual void FUN_009E3300(const float*, float*, float*);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
};

class GFxVertexInterface_XY32f : public GFxVertexInterface {
public:
    virtual ~GFxVertexInterface_XY32f() {}
    virtual void vfunction2(float* out, float x, float y, float unused);
    virtual void vfunction3(float* out, float x, float y);
    virtual void FUN_009E3300(const float* src, float* x, float* y);
};
