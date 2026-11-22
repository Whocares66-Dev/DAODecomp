#include "GRefCountBaseImpl.h"
class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
 unsigned int* unk10; unsigned short unk14; short unk16, unk18; unsigned short unk1A, unk1C; int unk20, unk24; unsigned char unk28; unsigned short flags;
 template<int N> __forceinline bool Has() const { return (flags >> N) & 1 ? true : false; }
 __forceinline bool Get28() const { union { unsigned normalized; bool value; } v; if (unk28) v.normalized = 1; else v.normalized = 0; return v.value; }
 __forceinline void Set28(bool v) { flags |= 0x80; unk28 = v; }
 __forceinline void Set14(unsigned v) { flags |= 2; unk14 = (unsigned short)v; }
 __forceinline void Set16(int v) { flags |= 4; unk16 = (short)v; }
 __forceinline void Set18(int v) { flags |= 8; unk18 = (short)v; }
 __forceinline void Set1A(unsigned v) { flags |= 16; unk1A = (unsigned short)v; }
 __forceinline void Set1C(unsigned v) { flags |= 32; unk1C = (unsigned short)v; }
 __forceinline int Get20() const { return unk20; }
 __forceinline int Get24() const { return unk24; }
 __forceinline void Set20(int v) { unk20 = v; flags |= 1; }
 __forceinline void Set24(int v) { flags |= 0x100; unk24 = v; }
 GFxTextParagraphFormat() : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk20(0), unk24(0), unk28(0), flags(0) {}
 bool FUN_009A0340(unsigned int*);
 void FUN_009A0890(unsigned int*);
 GFxTextParagraphFormat FUN_009A09B0(const GFxTextParagraphFormat& other) throw();
};
// Intersects the formatting attributes shared by two paragraph formats.
// FUNCTION: 0x009A09B0
GFxTextParagraphFormat GFxTextParagraphFormat::FUN_009A09B0(const GFxTextParagraphFormat& other) throw() {
 GFxTextParagraphFormat result;
 if (Has<0>() && other.Has<0>() && Get20() == other.Get20()) { result.Set20(other.Get20()); }
 if (Has<7>() && other.Has<7>() && Get28() == other.Get28()) { result.Set28(other.Get28()); }
 if (Has<1>() && other.Has<1>() && unk14 == other.unk14) { result.Set14(other.unk14); }
 if (Has<2>() && other.Has<2>() && unk16 == other.unk16) { result.Set16(other.unk16); }
 if (Has<3>() && other.Has<3>() && unk18 == other.unk18) { result.Set18(other.unk18); }
 if (Has<4>() && other.Has<4>() && unk1A == other.unk1A) { result.Set1A(other.unk1A); }
 if (Has<5>() && other.Has<5>() && unk1C == other.unk1C) { result.Set1C(other.unk1C); }
 if (Has<6>() && other.Has<6>() ) { unsigned* value = other.unk10; if (FUN_009A0340(value)) result.FUN_009A0890(value); }
 if (Has<8>() && other.Has<8>() && Get24() == other.Get24()) { result.Set24(other.Get24()); }
 return result;
}

