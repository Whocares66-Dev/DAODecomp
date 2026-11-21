#pragma once

namespace GFxResourceKey {
class KeyInterface {
public:
    virtual ~KeyInterface() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual int vf18(int);
    KeyInterface* vfunction1(unsigned char flags);
    static void GFxResourceKey_KeyInterface_dtor_at_c1b7b0();
};
}
