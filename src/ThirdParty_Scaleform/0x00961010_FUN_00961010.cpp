#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

class GFxFont : public GRefCountBaseImpl
{
  public:
    float unk10, unk14, unk18;
    int unk1C;
    virtual ~GFxFont() throw();
    __forceinline GFxFont() throw() : unk10(0.0), unk14(0.0), unk18(0.0), unk1C(0)
    {
        SetRefCountMode(1);
    }
};
template <class T> class GPodVector
{
  public:
    T *unk0;
    int unk4, unk8;
    __forceinline GPodVector() throw() : unk0(0), unk4(0), unk8(0)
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
    Stub unk10;
    int unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    virtual ~GFxCompactedFont() throw();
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
class GFxFontDataCompactedGfx : public GFxFont
{
  public:
    int unk20;
    GPodVector<unsigned char> unk24;
    GFxCompactedFont<GPodVector<unsigned char> > unk30;
    virtual ~GFxFontDataCompactedGfx() throw();
    GFxFontDataCompactedGfx();
};
// Initializes a compacted font and its backing vector.
// FUNCTION: 0x00961010
GFxFontDataCompactedGfx::GFxFontDataCompactedGfx() : unk20(0), unk30(&unk24)
{
}
