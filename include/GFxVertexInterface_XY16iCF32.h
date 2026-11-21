#pragma once

struct VertexData { int pad[2]; int value; };

class GFxVertexInterface {
public:
    virtual ~GFxVertexInterface() {}
    virtual void vfunction2(short*, float, float, unsigned);
    virtual void vfunction3(short*, float, float);
    virtual void Get(char*, float*, float*);
    virtual void unk10();
    virtual void SetIndex(char*, int);
    virtual int GetOther(char*);
    virtual int GetIndex(char*);
};

class GFxVertexInterface_XY16iCF32 : public GFxVertexInterface {
public:
    virtual ~GFxVertexInterface_XY16iCF32() {}
    virtual void vfunction2(short* out, float x, float y, unsigned value);
    static void __stdcall FUN_009E3390(GFxVertexInterface_XY16iCF32*, int);
    static int __stdcall FUN_009E33A0(VertexData*);
    int unk4;
    int unk8;
};

