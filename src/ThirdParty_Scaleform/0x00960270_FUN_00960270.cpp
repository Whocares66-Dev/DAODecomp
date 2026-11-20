#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct RefOps { void (__thiscall *add)(void*); void (__fastcall *release)(void*, int); };
struct Font { virtual void f0(); virtual Font* f1(); int unk4; RefOps* unk8; };
class GFxResource { public: virtual ~GFxResource() throw() {} int unk4; volatile int unk8; GFxResource() : unk4(1), unk8(0) {} };
class GFxFontResource : public GFxResource { public: Font* volatile unkC; Font* volatile unk10; int unk14, unk18, unk1C; char unk20; int unk24; short unk28, unk2A; GFxFontResource(Font* volatile, int);
 __declspec(nothrow) __forceinline void SetFonts(Font* font) {
 if (font) font->unk8->add(font);
 Font* old = unkC; if (old) old->unk8->release(old, 0);
 unkC = font;
 Font* other; if (font) other = font->f1(); else other = 0;
 _ReadWriteBarrier();
 if (other) other->unk8->add(other);
 Font* old10=unk10; if(old10) old10->unk8->release(old10,0);
 unk10 = other;
}
 };
// Initializes a font resource and retains its font objects.
// FUNCTION: 0x00960270
GFxFontResource::GFxFontResource(Font* volatile input, int value) : unkC(0) {
 Font* font = input; unk10=0; unk14=value; unk18=0; unk1C=0;
 SetFonts(font);
 unk20 = 0; unk24 = 0; unk28 = 0; unk2A = 0;
}



