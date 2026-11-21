#pragma once
struct Holder;
struct KeyBits {
    unsigned sizeAndFlags; unsigned pad[2];
    __forceinline unsigned Size() const { return sizeAndFlags & 0x7fffffff; }
    __forceinline const char* Data() const { return (const char*)(this + 1); }
};
struct KeyData { int pad[4]; KeyBits* bits; unsigned x14, x18, x1c, x20, x24; };
namespace GFxResourceKey {
class KeyInterface {
public:
    virtual ~KeyInterface() {}
    virtual void vf04();
    virtual void vf08();
    virtual int vfunction4(int);
    virtual unsigned vfunction5(KeyData*);
    virtual unsigned char vfunction6(void*, int*);
    virtual void vf18();
};
}
class GFxMovieDataDefFileKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxMovieDataDefFileKeyInterface() {}
    virtual void vf04();
    virtual void vf08();
    virtual int vfunction4(int);
    virtual unsigned vfunction5(KeyData* key);
    virtual unsigned char vfunction6(void* param_1, int* param_2);
    static int __stdcall FUN_00917A10(Holder* p);
    unsigned int FUN_00917A20(int param_2);
};

