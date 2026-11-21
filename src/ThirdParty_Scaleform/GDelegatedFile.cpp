#include "../../include/GDelegatedFile.h"

GDelegatedFile::GDelegatedFile() {}

// From src/ThirdParty_Scaleform/0x0041B910_FUN_0041B910.cpp
// FUNCTION: 0x0041B910
int GDelegatedFile::vf1()
{
    return pFile->vf1();
}

// From src/ThirdParty_Scaleform/0x0041B940_FUN_0041B940.cpp
// FUNCTION: 0x0041B940
void GDelegatedFile::v3()
{
    pFile->v3();
}

// From src/ThirdParty_Scaleform/0x0041B950_FUN_0041B950.cpp
// FUNCTION: 0x0041B950
void GDelegatedFile::v4()
{
    pFile->v4();
}

// From src/ThirdParty_Scaleform/0x0041B960_FUN_0041B960.cpp
// FUNCTION: 0x0041B960
void GDelegatedFile::Slot14()
{
    delegatedFile->Slot14();
}

// From src/ThirdParty_Scaleform/0x0041B970_FUN_0041B970.cpp
// FUNCTION: 0x0041B970
void GDelegatedFile::v6()
{
    pFile->v6();
}

// From src/ThirdParty_Scaleform/0x0041B980_FUN_0041B980.cpp
// FUNCTION: 0x0041B980
int GDelegatedFile::v8()
{
    return pFile->v8();
}

// From src/ThirdParty_Scaleform/0x0041B990_FUN_0041B990.cpp
// FUNCTION: 0x0041B990
int GDelegatedFile::vf24(int x)
{
    return GFileConstants->vf24(x);
}

// From src/ThirdParty_Scaleform/0x0041B9A0_FUN_0041B9A0.cpp
// FUNCTION: 0x0041B9A0
int GDelegatedFile::vfunction11(void* a, void* b)
{
    return pFile->vfunction11(a, b);
}

// From src/ThirdParty_Scaleform/0x0041B9B0_FUN_0041B9B0.cpp
// FUNCTION: 0x0041B9B0
int GDelegatedFile::Slot11(int x)
{
    return file->Slot11(x);
}

// From src/ThirdParty_Scaleform/0x0041B9C0_FUN_0041B9C0.cpp
// FUNCTION: 0x0041B9C0
void GDelegatedFile::unk30() {
    unk10->unk30();
}

// From src/ThirdParty_Scaleform/0x0041B9D0_FUN_0041B9D0.cpp
// FUNCTION: 0x0041B9D0
void GDelegatedFile::v13()
{
    pFile->v13();
}

// From src/ThirdParty_Scaleform/0x0041B9E0_FUN_0041B9E0.cpp
// FUNCTION: 0x0041B9E0
int GDelegatedFile::unk38(int a) {
    return unk10->unk38(a);
}

// From src/ThirdParty_Scaleform/0x0041B9F0_FUN_0041B9F0.cpp
// FUNCTION: 0x0041B9F0
void GDelegatedFile::v15(int a, int b, int c) {
    unk10->v15(a, b, c);
    _ReadWriteBarrier();
}

// From src/ThirdParty_Scaleform/0x0041BA10_FUN_0041BA10.cpp
// FUNCTION: 0x0041BA10
void GDelegatedFile::v16(int x) {
    pFile->v16(x);
}

// From src/ThirdParty_Scaleform/0x0041BA20_FUN_0041BA20.cpp
// FUNCTION: 0x0041BA20
int GDelegatedFile::vf44(int x) { return file->vf44(x); }

// From src/ThirdParty_Scaleform/0x0041BA30_FUN_0041BA30.cpp
// FUNCTION: 0x0041BA30
void GDelegatedFile::unk48() {
    delegatedFile->unk48();
}
