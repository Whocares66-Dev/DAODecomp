#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "PrereqItem.h"

// An add-in's entry as read from an XML file (constructors 0x005F3240, copy
// 0x005F2A90): 23 pool strings, a block of scalar fields at +0x16C..+0x184 and
// the prerequisites array (ECDynArray<PrereqItem>, 0x00485550 / 0x0049CCE0);
// 0x2C4 bytes.
struct AddInXmlEntry
{
    ECBase::ECString w0;
    ECBase::ECString w1;
    ECBase::ECString w2;
    ECBase::ECString w3;
    ECBase::ECString w4;
    ECBase::ECString w5;
    ECBase::ECString w6;
    ECBase::ECString w7;
    ECBase::ECString w8;
    ECBase::ECString w9;
    ECBase::ECString w10;
    ECBase::ECString w11;
    ECBase::ECString w12;
    int unk16C;
    int unk170;
    int unk174;
    unsigned char unk178;
    unsigned char unk179;
    unsigned char unk17A;
    unsigned char pad17B;
    int unk17C;
    int unk180;
    ECBase::ECString w13;
    ECBase::ECString w14;
    ECBase::ECString w15;
    ECBase::ECString w16;
    ECBase::ECString w17;
    ECBase::ECString w18;
    ECBase::ECString w19;
    ECBase::ECString w20;
    ECBase::ECString w21;
    ECBase::ECString w22;
    ECBase::ECDynArray<PrereqItem> prereqs;
    int unk2AC;
    int unk2B0;
    int unk2B4;
    int unk2B8;
    int unk2BC;
    int unk2C0;
    AddInXmlEntry();                                      // 0x005F3240
    AddInXmlEntry(const AddInXmlEntry &other);            // 0x005F2A90
    ~AddInXmlEntry();                                     // 0x005F1FC0
    AddInXmlEntry &operator=(const AddInXmlEntry &other); // 0x005F26E0
    void ToAddInRecord(class AddInRecord *out);           // 0x005F3AB0
    bool IsComplete();                                    // 0x005EE150
};
