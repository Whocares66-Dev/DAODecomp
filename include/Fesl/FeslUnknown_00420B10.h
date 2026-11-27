#pragma once

#include "Fesl/FeslUnknown_0041E270.h"

namespace Fesl {

// Constructed by 0x00425500 with vftable 0x00AE36D4.
class FeslUnknown_00420B10 : public FeslUnknown_0041E270 {
public:
    FeslUnknown_00420B10(); // 0x00425500
    virtual ~FeslUnknown_00420B10(); // 0x0042A090 (scalar deleting)
    virtual const char* GetUnk04() const; // 0x006EF100
    virtual unsigned __int64 GetUnk88() const; // 0x00425560
    // Slot 3 folds with a FESL root getter at 0x0042F980.
    virtual unsigned GetUnkAC() const;
    virtual int FUN_00420BA0(int index) const; // 0x00420BA0
    virtual unsigned __int64 GetUnkB0() const; // 0x00425570
    virtual unsigned char FUN_00420B40(unsigned* out); // 0x00420B40
    virtual unsigned char FUN_00420B70(unsigned* out); // 0x00420B70

    void FUN_00420B10(int first, int second); // 0x00420B10

private:
    char unk04[0x84];
    unsigned unk88;
    unsigned unk8C;
    int unk90;
    int unk94;
    int unk98;
    unsigned char unk9C[13];
    char padA9[3];
    unsigned unkAC;
    unsigned unkB0;
    unsigned unkB4;
    unsigned char unkB8;
    unsigned char data[36];
    unsigned char active;
};

} // namespace Fesl
