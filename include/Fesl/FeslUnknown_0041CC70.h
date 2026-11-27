#pragma once

namespace Fesl {

// The abstract interface at 0x00AE199C has the deleting destructor followed
// by twelve pure virtual slots. Its destructor writes only the primary vptr.
class FeslUnknown_0041CC70 {
public:
    virtual ~FeslUnknown_0041CC70(); // 0x0041CC70
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
};

} // namespace Fesl
