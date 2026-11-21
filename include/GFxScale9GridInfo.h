#pragma once

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl { public: ~GRefCountBase() throw(); };

class GMatrix2D {
public:
    float m[6];
    void SetIdentity() throw();
    GMatrix2D() throw() { SetIdentity(); }
    void Copy(const GMatrix2D& o) { m[0]=o.m[0]; m[1]=o.m[1]; m[2]=o.m[2]; m[3]=o.m[3]; m[4]=o.m[4]; m[5]=o.m[5]; }
};

struct GRect { int x1,y1,x2,y2; };

struct GRectF { float x1,y1,x2,y2; void Set(float a,float b,float c,float d) { x1=a; y1=b; x2=c; y2=d; } };

struct GFxScale9GridInfo : public GRefCountBase<GFxScale9GridInfo> {
public:
    virtual ~GFxScale9GridInfo();  // slot 0, 0x009D57D0
    GFxScale9GridInfo(const GRect&, const GMatrix2D&, const GMatrix2D&, float, const GRectF&);
    GRect unk10;
    GMatrix2D unk20, unk38;
    float unk50;
    GRectF unk54;
    bool unk64;
    char pad65[0x13];
    GMatrix2D unk78, unk90[9];
    int unk168, unk16C, unk170;
};


