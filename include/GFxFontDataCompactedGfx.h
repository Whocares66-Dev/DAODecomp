#pragma once
class GMemory { public: static void __stdcall Free(void*); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); };
struct UnknownObject;
struct UnknownInterface { void* unused; void (__fastcall *destroy)(UnknownObject*, int); };
struct UnknownObject { int pad[2]; UnknownInterface* iface; };
struct ObjectRef { UnknownObject* ptr; ~ObjectRef() throw() { if (ptr) ptr->iface->destroy(ptr, 0); } };
struct Buffer { void* ptr; ~Buffer() throw() { if (ptr) GMemory::Free(ptr); } };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxFont : public GRefCountBase<GFxFont> { public: virtual ~GFxFont() throw() {} virtual int GetTechnique(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual float FUN_009601C0(int) = 0; virtual float FUN_00960230(unsigned,unsigned) = 0; virtual float vfunction11(int); virtual float vfunction12(int); virtual void vf30(); virtual int GetColumnCount(); virtual void vf38(); virtual bool vfunction16(); virtual void vf40(); int pad[7]; };
struct FontBytes { int pad[2]; unsigned char* volatile bytes; };
struct GFxFont_data : GRefCountBaseImpl {
    int pad[3]; FontBytes* unk40; int unk44; volatile unsigned unk48; int pad4c[4]; Buffer unk2C;
    float FUN_0095EEF0(unsigned, unsigned);
    float FUN_009607E0(int);
};
class GFxFontDataCompactedGfx : public GFxFont {
public:
    virtual ~GFxFontDataCompactedGfx() throw();
    virtual int GetTechnique();
    virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual float FUN_009601C0(int); virtual float FUN_00960230(unsigned, unsigned);
    virtual float vfunction11(int);
    virtual float vfunction12(int);
    virtual void vf30(); virtual int GetColumnCount(); virtual void vf38(); virtual bool vfunction16(); virtual void vf40();

    ObjectRef unk20; int pad24[2]; Buffer unk2C;
    GFxFont_data data; int pad60;
    union { unsigned unk64; int field_0x64; };
};


