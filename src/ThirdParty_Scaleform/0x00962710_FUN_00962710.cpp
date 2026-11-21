#include <string.h>
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    bool SetRefCountMode(unsigned int);
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
};
class GFxFont : public GRefCountBaseImpl {
public:
    float unk10, unk14, unk18;
    unsigned unk1C;
    __forceinline GFxFont(unsigned flags) : unk10(0.0), unk14(0.0), unk18(0.0), unk1C(flags) { SetRefCountMode(1); }
    virtual ~GFxFont() throw();
};
class GMemory { public: static void* __stdcall Alloc(unsigned); };
template<class T> struct GArrayDataBase { T* unk0; unsigned unk4, unk8; __forceinline GArrayDataBase() : unk0(0), unk4(0), unk8(0) {} };
class GFxFontData : public GFxFont {
public:
    char* unk20;
    unsigned unk24; GArrayDataBase<unsigned> unk28; unsigned unk34; GArrayDataBase<unsigned> unk38; unsigned unk44;
    GFxFontData(const char*, unsigned) throw();
    virtual ~GFxFontData() throw();
};
// Initializes font data and copies its name.
// FUNCTION: 0x00962710
GFxFontData::GFxFontData(const char* name, unsigned flags) throw() : GFxFont(flags), unk20(0), unk24(0), unk34(0), unk44(0) {
    unk20 = (char*)GMemory::Alloc(strlen(name) + 1);
    if (unk20) strcpy_s(unk20, strlen(name) + 1, name);
    unk1C |= 0x2000;
}


