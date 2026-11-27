#include "AddInXmlEntry.h"

template<> ECBase::ECDynArray<PrereqItem>::ECDynArray(unsigned int);
template<> ECBase::ECDynArray<PrereqItem>::ECDynArray(const ECBase::ECDynArray<PrereqItem>& other);
template<> ECBase::ECDynArray<PrereqItem>::~ECDynArray();
template<> ECBase::ECDynArray<PrereqItem>& ECBase::ECDynArray<PrereqItem>::operator=(
    const ECBase::ECDynArray<PrereqItem>& other);

// FUNCTION: 0x005F1FC0
AddInXmlEntry::~AddInXmlEntry()
{
}

// FUNCTION: 0x005F26E0
AddInXmlEntry& AddInXmlEntry::operator=(const AddInXmlEntry& other)
{
    w0.operator=(other.w0);
    w1.operator=(other.w1);
    w2.operator=(other.w2);
    w3.operator=(other.w3);
    w4.operator=(other.w4);
    w5.operator=(other.w5);
    w6.operator=(other.w6);
    w7.operator=(other.w7);
    w8.operator=(other.w8);
    w9.operator=(other.w9);
    w10.operator=(other.w10);
    w11.operator=(other.w11);
    w12.operator=(other.w12);
    unk16C = other.unk16C;
    unk170 = other.unk170;
    unk174 = other.unk174;
    unk178 = other.unk178;
    unk179 = other.unk179;
    unk17A = other.unk17A;
    unk17C = other.unk17C;
    unk180 = other.unk180;
    w13.operator=(other.w13);
    w14.operator=(other.w14);
    w15.operator=(other.w15);
    w16.operator=(other.w16);
    w17.operator=(other.w17);
    w18.operator=(other.w18);
    w19.operator=(other.w19);
    w20.operator=(other.w20);
    w21.operator=(other.w21);
    w22.operator=(other.w22);
    prereqs = other.prereqs;
    unk2AC = other.unk2AC;
    unk2B0 = other.unk2B0;
    unk2B4 = other.unk2B4;
    unk2B8 = other.unk2B8;
    unk2BC = other.unk2BC;
    unk2C0 = other.unk2C0;
    return *this;
}

// From src/Resources/0x005F2A90_AddInXmlEntry_AddInXmlEntry.cpp
// FUNCTION: 0x005F2A90
AddInXmlEntry::AddInXmlEntry(const AddInXmlEntry& other)
    : w0(other.w0), w1(other.w1), w2(other.w2), w3(other.w3), w4(other.w4),
      w5(other.w5), w6(other.w6), w7(other.w7), w8(other.w8), w9(other.w9),
      w10(other.w10), w11(other.w11), w12(other.w12),
      unk16C(other.unk16C), unk170(other.unk170), unk174(other.unk174),
      unk178(other.unk178), unk179(other.unk179), unk17A(other.unk17A),
      unk17C(other.unk17C), unk180(other.unk180),
      w13(other.w13), w14(other.w14), w15(other.w15), w16(other.w16), w17(other.w17),
      w18(other.w18), w19(other.w19), w20(other.w20), w21(other.w21), w22(other.w22),
      prereqs(other.prereqs),
      unk2AC(other.unk2AC), unk2B0(other.unk2B0), unk2B4(other.unk2B4),
      unk2B8(other.unk2B8), unk2BC(other.unk2BC), unk2C0(other.unk2C0)
{
}

// From src/Resources/0x005F3240_AddInXmlEntry_AddInXmlEntry.cpp
// FUNCTION: 0x005F3240
AddInXmlEntry::AddInXmlEntry() : prereqs(0)
{
}
