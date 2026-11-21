#pragma once

struct WrappedResourceKey { int pad; int FUN_0095EAF0(int value); };

class GFxResourceKey {
public:
class KeyInterface {
public:
    virtual ~KeyInterface();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual unsigned vfunction5(unsigned);
    virtual unsigned char vfunction6(WrappedResourceKey*, int*);
    virtual void vf18();
};
};

class GFxSystemFontResourceKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxSystemFontResourceKeyInterface();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual unsigned vfunction5(unsigned);
    virtual unsigned char vfunction6(WrappedResourceKey* param1, int* param2);
};
