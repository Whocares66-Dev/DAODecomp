#include <intrin.h>
struct GString { int* p; int FUN_0090EEA0(); void FUN_0090F390(int); };
struct UnknownRef;
struct RefVTable { void (__thiscall *add)(UnknownRef*); void (__fastcall *release)(UnknownRef*, int); };
struct UnknownRef { int pad[2]; RefVTable* vt; };
__forceinline void assignRef(UnknownRef*& dst, UnknownRef* p) { if (p) p->vt->add(p); if (dst) dst->vt->release(dst,0); dst=p; }
struct GFxTextFormat {
 int pad[4]; GString unk10; GString unk14; UnknownRef* unk18; int* unk1C; unsigned unk20; unsigned short unk24; short unk26;
 unsigned char unk28, unk29; unsigned short unk2A;
 GFxTextFormat(const GFxTextFormat&) throw();
 void FUN_009A0E20(unsigned char); void FUN_009A0E80(unsigned char); void FUN_009A0280(unsigned char); void FUN_009A02A0(unsigned char);
 const GString& FUN_009A0850() const; void FUN_009A0B80(const GString&); void FUN_009A0DF0(int*); void FUN_009A0260(int*);
 __forceinline unsigned get26() const { return (unsigned short)unk26; }
 __forceinline void set26(unsigned v) { unsigned w; if (v <= 0x10000) w = (unsigned short)v; else w = 0xffff; unk2A |= 8; unk26 = (unsigned short)w; }
 __forceinline void setref(UnknownRef* p) { if(p) p->vt->add(p); if(unk18) unk18->vt->release(unk18,0); unk18=p; }
 __forceinline bool has9() const { return ((unsigned char)(unk2A >> 9) & 1) != 0; }
 GFxTextFormat FUN_009A0EE0(const GFxTextFormat& other) const;
};
// Combines two text formats.
// FUNCTION: 0x009A0EE0
GFxTextFormat GFxTextFormat::FUN_009A0EE0(const GFxTextFormat& other) const {
 volatile int tmp = 0;
 GFxTextFormat out(*this);
 if ((unsigned char)(other.unk2A >> 4) & 1) out.FUN_009A0E20((unsigned char)other.unk28 & 1);
 if ((unsigned char)(other.unk2A >> 5) & 1) out.FUN_009A0E80((unsigned char)(other.unk28 >> 1) & 1);
 if ((unsigned char)(other.unk2A >> 6) & 1) out.FUN_009A0280((unsigned char)(other.unk28 >> 2) & 1);
 if ((unsigned char)(other.unk2A >> 7) & 1) out.FUN_009A02A0((unsigned char)(other.unk28 >> 3) & 1);
 if (other.unk2A & 1) { unsigned v=other.unk20; out.unk2A |= 1; out.unk20=v; }
 if ((unsigned char)(other.unk2A >> 10) & 1) { unsigned v=(*(const unsigned char*)((const char*)&other.unk20+3) << 24) | (out.unk20 & 0xffffff); out.unk2A |= 0x400; out.unk20=v; }
 if ((unsigned char)(other.unk2A >> 1) & 1) { unsigned short v=other.unk24; out.unk2A |= 2; out.unk24=v; }
 if ((unsigned char)(other.unk2A >> 3) & 1) out.set26(other.get26());
 if ((unsigned char)(other.unk2A >> 2) & 1) out.FUN_009A0B80(other.FUN_009A0850());
 if ((unsigned char)(other.unk2A >> 11) & 1) out.FUN_009A0DF0(other.unk1C);
 if ((other.unk2A & 0x100) && !const_cast<GString&>(other.unk14).FUN_0090EEA0()) { out.unk14.FUN_0090F390(0); out.unk2A &= 0xfeff; } else if ((other.unk2A & 0x100) && const_cast<GString&>(other.unk14).FUN_0090EEA0()) out.FUN_009A0260((int*)&other.unk14);
 const volatile unsigned short& flags = other.unk2A;
 unsigned char has = (unsigned char)(flags >> 9);
 if (!(has & 1)) return out;
 assignRef(out.unk18, other.unk18); out.unk2A |= 0x200;
 return out;
}
