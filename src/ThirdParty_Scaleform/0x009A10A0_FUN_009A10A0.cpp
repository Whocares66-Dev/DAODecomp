#include "GRefCountBaseImpl.h"

struct GStringData {
    int header[3];
    char text[1];
};

struct GString {
    GStringData* data;
    GString() throw() { FUN_0090F280(); }
    void FUN_0090F280();
    unsigned FUN_0090EEA0() const;
};

int __stdcall FUN_0090F000(const char*, const char*);
__declspec(noalias) float FUN_00915B20(float);

__forceinline int compareNames(const GString& left, const GStringData* right)
{
    return FUN_0090F000(left.data->text, right->text);
}

class GFxTextHTMLImageTagDesc;

template<class T>
struct GPtr {
    T* p;
    __forceinline GPtr() : p(0) {}
};

class GFxTextFormat : public GRefCountBaseImpl {
public:
    GString unk10, unk14;
    GPtr<GFxTextHTMLImageTagDesc> image;
    GPtr<GRefCountBaseImpl> unk1C;
    union {
        unsigned color;
        struct { unsigned char blue, green, red, alpha; };
    };
    short spacing;
    unsigned short unk26;
    unsigned char bits;
    unsigned short flags;

    template<int N> __forceinline unsigned char Flag() const {
        return (unsigned char)(flags >> N);
    }
    __forceinline void SetColor(unsigned value) {
        flags |= 1;
        color = value;
    }
    __forceinline void SetAlpha(unsigned char value) {
        color = (color & 0xffffff) | ((unsigned)value << 24);
        flags |= 0x400;
    }
    __forceinline unsigned short GetUnk26() const { return unk26; }
    __forceinline void SetUnk26(unsigned value) {
        if (value <= 0x10000)
            value = (unsigned short)value;
        else
            value = 0xffff;
        flags |= 8;
        unk26 = (unsigned short)value;
    }

    void FUN_009A0E20(unsigned char);
    void FUN_009A0E80(unsigned char);
    void FUN_009A0280(unsigned char);
    void FUN_009A02A0(unsigned char);
    const GString& FUN_009A0850() const;
    void FUN_009A0B80(const GString&);
    GRefCountBaseImpl* FUN_00991E40() const;
    void FUN_009A0DF0(GRefCountBaseImpl*);
    void FUN_009A0260(const GString&);
    GFxTextHTMLImageTagDesc* FUN_00985B50() const;
    void FUN_00985B10(GFxTextHTMLImageTagDesc*);

    __forceinline GFxTextFormat(const GFxTextFormat&, const GFxTextFormat&) throw();
    GFxTextFormat FUN_009A10A0(const GFxTextFormat& other) const throw();
};

__forceinline GFxTextFormat::GFxTextFormat(const GFxTextFormat& first,
                                          const GFxTextFormat& other) throw()
    : color(0xff000000), spacing(0), unk26(0), bits(0), flags(0)
{
    SetRefCountMode(1);
    if ((first.Flag<4>() & 1) && (other.Flag<4>() & 1) &&
        (first.bits & 1) == (other.bits & 1))
        FUN_009A0E20(other.bits & 1);
    if ((first.Flag<5>() & 1) && (other.Flag<5>() & 1) &&
        (first.bits >> 1 & 1) == (other.bits >> 1 & 1))
        FUN_009A0E80(other.bits >> 1 & 1);
    if ((first.Flag<6>() & 1) && (other.Flag<6>() & 1) &&
        (first.bits >> 2 & 1) == (other.bits >> 2 & 1))
        FUN_009A0280(other.bits >> 2 & 1);
    if ((first.Flag<7>() & 1) && (other.Flag<7>() & 1) &&
        (first.bits >> 3 & 1) == (other.bits >> 3 & 1))
        FUN_009A02A0(other.bits >> 3 & 1);

    if ((first.flags & 1) && (other.flags & 1) && first.color == other.color)
        SetColor(other.color);
    if ((first.Flag<10>() & 1) && (other.Flag<10>() & 1) && first.alpha == other.alpha)
        SetAlpha(other.alpha);

    if ((first.Flag<1>() & 1) && (other.Flag<1>() & 1)) {
        float firstSpacing = FUN_00915B20((float)first.spacing);
        short value = other.spacing;
        if (firstSpacing == FUN_00915B20((float)value)) {
            flags |= 2;
            unsigned raw = (unsigned short)value;
            __assume(raw <= 65535u);
            spacing = (short)(raw > 65535u ? 65535u : raw);
        }
    }
    if ((first.Flag<3>() & 1) && (other.Flag<3>() & 1) &&
        first.GetUnk26() == other.GetUnk26())
        SetUnk26(other.GetUnk26());

    if ((first.Flag<2>() & 1) && (other.Flag<2>() & 1) &&
        !compareNames(first.unk10, other.unk10.data))
        FUN_009A0B80(other.FUN_009A0850());
    if ((first.Flag<11>() & 1) && (other.Flag<11>() & 1) &&
        first.FUN_00991E40() == other.FUN_00991E40())
        FUN_009A0DF0(other.FUN_00991E40());
    if ((first.flags & 0x100) && first.unk14.FUN_0090EEA0() &&
        (other.flags & 0x100) && other.unk14.FUN_0090EEA0() &&
        !compareNames(first.unk14, other.unk14.data))
        FUN_009A0260(other.unk14);
    if ((first.Flag<9>() & 1) && (other.Flag<9>() & 1) &&
        first.FUN_00985B50() == other.FUN_00985B50())
        FUN_00985B10(other.FUN_00985B50());
}

// Returns the formatting attributes common to both text formats.
// FUNCTION: 0x009A10A0
GFxTextFormat GFxTextFormat::FUN_009A10A0(const GFxTextFormat& other) const throw()
{
    return GFxTextFormat(*this, other);
}
