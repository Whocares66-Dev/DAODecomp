#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

class GFxFont : public GRefCountBaseImpl
{
  public:
    virtual ~GFxFont() throw();
    float unk10, unk14, unk18;
    int unk1C;
    __forceinline GFxFont() throw()
    {
        unk10 = 0.0;
        unk14 = 0.0;
        unk18 = 0.0;
        unk1C = 0;
        SetRefCountMode(1);
    }
};
template <class T, int N> class GPodBVector
{
  public:
    int unk0, unk4, unk8, unkC, unk10;
    __forceinline GPodBVector() throw() : unk0(0), unk4(0), unk8(0), unkC(0), unk10(0x100)
    {
    }
};
class Stub
{
  public:
    void SetDword_0x0(unsigned int) throw();
};
template <class T> class GFxCompactedFont : public GRefCountBaseImpl
{
  public:
    virtual ~GFxCompactedFont() throw();
    Stub unk10;
    int pad14[4];
    int unk24, unk28, unk2C;
    __forceinline GFxCompactedFont(T *p) throw()
    {
        unk10.SetDword_0x0((unsigned int)p);
        unk24 = 0;
        unk28 = 0;
        unk2C = 0;
    }
};
// The compacted glyph data's own block (both instantiations share the deleting
// destructor 0x00960550).
template <class T> GFxCompactedFont<T>::~GFxCompactedFont() throw()
{
    if (unk2C)
        GMemory::Free((void *)unk2C);
}
class GFxFontDataCompactedSwf : public GFxFont
{
  public:
    virtual ~GFxFontDataCompactedSwf() throw();
    int unk20;
    GPodBVector<unsigned char, 12> unk24;
    GFxCompactedFont<GPodBVector<unsigned char, 12> > unk38;
    int pad68[5];
    int unk7C;
    GFxFontDataCompactedSwf();
};
// Initializes the compacted SWF font and its storage.
// FUNCTION: 0x00960ED0
GFxFontDataCompactedSwf::GFxFontDataCompactedSwf() : unk20(0), unk38(&unk24), unk7C(0)
{
}
