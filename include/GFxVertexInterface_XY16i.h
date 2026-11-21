#pragma once
class GFxVertexInterface {
public:
    virtual ~GFxVertexInterface() {}
    virtual void vfunction2(short*, float, float, int);
    virtual void vfunction3(short*, float, float);
    virtual void Get(char*, float*, float*);
    virtual void unk10();
    virtual void SetIndex(char*, int);
    virtual int GetOther(char*);
    virtual int GetIndex(char*);
};
class GFxVertexInterface_XY16i : public GFxVertexInterface {
public:
    virtual ~GFxVertexInterface_XY16i() {}
    virtual void vfunction2(short* out, float x, float y, int unused);
    virtual void vfunction3(short*, float, float);
    virtual void Get(char*, float*, float*);
};
