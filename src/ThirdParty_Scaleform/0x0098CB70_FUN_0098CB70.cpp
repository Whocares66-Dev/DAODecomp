struct GFxTextFormat;
struct GFxTextParagraphFormat;
class Unknown {
public:
 unsigned short* data; unsigned unk4;
 __declspec(noinline) unsigned short* FUN_00984FC0(unsigned index);
 __declspec(noinline) bool FUN_009850F0();
 void FUN_0098BD20(void*, GFxTextFormat*);
};
unsigned short* Unknown::FUN_00984FC0(unsigned index) {
 if (data != 0 && index < unk4) return data + index;
 return 0;
}
bool Unknown::FUN_009850F0() {
 if (unk4 > 0) { unsigned short c = *FUN_00984FC0(unk4 - 1); return (c == 13 || c == 10) ? 1 : 0; }
 return false;
}
struct FUN_00986B60_Layout { Unknown* GetLast() const; };
struct TextThing : FUN_00986B60_Layout {
 int pad0[4]; void* unk10; int pad14[4]; GFxTextFormat* unk24;
 Unknown* FUN_0098C3D0(GFxTextParagraphFormat*); void FUN_0098CB70();
};
// Checks the last paragraph and processes its formats unless it ends in a line ending.
// FUNCTION: 0x0098CB70
void TextThing::FUN_0098CB70() {
 Unknown* v = GetLast();
 if (!v) v = FUN_0098C3D0(0);
 if (v && !v->FUN_009850F0()) v->FUN_0098BD20(unk10, unk24);
}
