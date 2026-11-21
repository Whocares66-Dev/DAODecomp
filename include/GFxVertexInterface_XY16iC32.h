#pragma once

struct VertexXY16iC32 { short x, y; unsigned color; };

class GFxVertexInterface {
public:
    virtual ~GFxVertexInterface() {}
    virtual void FUN_009E3320(VertexXY16iC32*, float, float, unsigned);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
};
class GFxVertexInterface_XY16iC32 : public GFxVertexInterface {
public:
    virtual ~GFxVertexInterface_XY16iC32() {}
    virtual void FUN_009E3320(VertexXY16iC32* vertex, float x, float y, unsigned color);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf18();
};
