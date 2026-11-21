#pragma once
namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int unk4, unk8, unkC; };
template<class T, int N> class GPodBVector { public: int data[5]; ~GPodBVector() throw(); };
template<class T> class GPtr { public: T* p; ~GPtr() throw() { if (p) { void (__fastcall *f)(T*, int) = (void (__fastcall *)(T*, int))(*(void*** )((char*)p + 8))[1]; f(p, 0); } } };
template<class T> class GFxCompactedFont { public:
 GRefCountBaseImpl base; int pad10; unsigned int glyphCount; int pad18[5]; void* unk2C; int pad30; unsigned int field_0x6c; int pad38[3]; int flag7C;
 float FUN_0095ECE0(int); double FUN_0095ED40(unsigned, unsigned);
 ~GFxCompactedFont() throw() { if (unk2C) GMemory::Free(unk2C); }
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxFont : public GRefCountBase<GFxFont> { public:
 virtual ~GFxFont() throw() {}
 virtual int GetTechnique(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual float vfunction9(unsigned); virtual float vfunction10(unsigned, unsigned); virtual float vfunction11(unsigned); virtual float vfunction12(unsigned);
 virtual void vf30(); virtual int GetColumnCount(); virtual void vf38(); virtual bool vfunction16(); virtual void vf40();
 int pad10[4];
};
class GFxFontDataCompactedSwf : public GFxFont {
public:
 virtual ~GFxFontDataCompactedSwf() throw();
 virtual int GetTechnique();
 virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual float vfunction9(unsigned int index);
 virtual float vfunction10(unsigned a, unsigned b);
 virtual float vfunction11(unsigned index);
 virtual float vfunction12(unsigned index);
 virtual void vf30(); virtual int GetColumnCount(); virtual void vf38();
 virtual bool vfunction16(); virtual void vf40();
 float FUN_009606C0(unsigned index); float FUN_00960770(unsigned index);
 GPtr<void> unk20; GPodBVector<unsigned char,12> unk24; GFxCompactedFont<GPodBVector<unsigned char,12> > unk38;
};
#define decoder unk38
#define GFxFont_data unk38


#define unk4C unk38.glyphCount
#define unk6C unk38.field_0x6c
#define unk7C unk38.flag7C


