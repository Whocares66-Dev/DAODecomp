#pragma once

class GFxGradientImageResourceKey;
struct GFxGradientImageResourceKeyPair {
    GFxGradientImageResourceKey* key;
    int value;
};
class GFxGradientImageResourceValue {
public:
    bool FUN_009CECB0(int value);
};
namespace GFxResourceKey {
class KeyInterface {
public:
    virtual ~KeyInterface();
    virtual void vf04();
    virtual void vf08();
    virtual int vfunction4(int);
    virtual void vf10();
    virtual bool vfunction6(GFxGradientImageResourceValue*, GFxGradientImageResourceKeyPair*);
    virtual void vf18();
};
}
class GFxGradientImageResourceKey : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxGradientImageResourceKey();
    virtual void vf04();
    virtual void vf08();
    virtual int vfunction4(int);
    virtual void vf10();
    virtual bool vfunction6(GFxGradientImageResourceValue* other, GFxGradientImageResourceKeyPair* pair);
    void FUN_009CE260();
    static void __stdcall FUN_009CED50(GFxGradientImageResourceKey* key);
};

