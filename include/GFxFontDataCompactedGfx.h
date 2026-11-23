#pragma once
#include "GFxFont.h"
class GMemory { public: static void __stdcall Free(void*); };
struct UnknownObject;
struct UnknownInterface { void* unused; void (__fastcall *destroy)(UnknownObject*, int); };
struct UnknownObject { int pad[2]; UnknownInterface* iface; };
struct ObjectRef { UnknownObject* ptr; ~ObjectRef() throw() { if (ptr) ptr->iface->destroy(ptr, 0); } };
struct Buffer { void* ptr; ~Buffer() throw() { if (ptr) GMemory::Free(ptr); } };
struct FontBytes { int pad[2]; unsigned char* volatile bytes; };
struct GFxFont_data : GRefCountBaseImpl {
    FontBytes* unk40; int unk44; volatile unsigned unk48; int pad4c[4]; Buffer unk2C;
    float FUN_0095EEF0(unsigned, unsigned);
    float FUN_009607E0(int);
};
class GFxFontDataCompactedGfx : public GFxFont {
public:
    virtual ~GFxFontDataCompactedGfx() throw();
    virtual GFxFont* GetTechnique();
    virtual void vf08(void*); virtual int vf0C(unsigned short); virtual void vf10(); virtual void vf14();
    virtual GRefCountedObject* Get(unsigned, unsigned); virtual void vf1C(); virtual float vfunction9(unsigned); virtual float vfunction10(unsigned, unsigned);
    virtual float vfunction11(unsigned);
    virtual float vfunction12(unsigned);
    virtual Rect* vf30(unsigned, Rect*); virtual int GetColumnCount(); virtual const char* vf38() const; virtual bool vf3C(); virtual void* vfunction17(void*);

    ObjectRef unk20; int pad24[2]; Buffer unk2C;
    GFxFont_data data; int pad60;
    union { unsigned unk64; int field_0x64; };
};


