#ifndef INC_GFXPATHDATASTORAGE_H
#define INC_GFXPATHDATASTORAGE_H

#include "gfx/GTypes.h"
#include "gfx/GContainers.h"

template <class ContainerType> class GFxPathDataEncoder
{
  public:
    ContainerType *Data;

    // Out of line (every instantiation folds to 0x008C9290: store the pointer).
    GFxPathDataEncoder(ContainerType &data);
    GFxPathDataEncoder() : Data(0)
    {
    }

    UInt GetSize() const
    {
        return Data->size();
    }
    void CutAt(UInt pos)
    {
        Data->cutAt(pos);
    }

    void WriteChar(char v)
    {
        Data->add(UByte(v));
    }
    void WriteUInt16fixlen(UInt v);   // 0x009D8860 (paged)
    void WriteSInt16fixlen(SInt v);   // 0x009D89B0 (paged)
    void WriteUInt32fixlen(UInt32 v); // 0x009D88D0 (paged)
    UInt WriteUInt15(UInt v);
    UInt WriteUInt30(UInt v);
    UInt WriteSInt30(SInt v);
    UInt WriteHLine(SInt x);
    UInt WriteVLine(SInt y);
    UInt WriteLine(SInt x, SInt y);
    UInt WriteQuad(SInt cx, SInt cy, SInt ax, SInt ay);
    void UpdateUInt32Fixlen(UInt pos, UInt32 v);
};

template <class ContainerType> class GFxPathDataDecoder
{
  public:
    const ContainerType *Data;

    // Out of line (all instantiations fold to 0x008C9290: store the pointer).
    GFxPathDataDecoder(const ContainerType &data);

    // 0x0095DDF0 (paged); inlined for the contiguous container (0x009613D0).
    UInt ReadUInt32fixlen(UInt pos) const
    {
        UInt p1 = pos + 1;
        UInt p2 = pos + 2;
        UInt p3 = pos + 3;
        UInt result = (*Data)[p3];
        result = (result << 8) | (*Data)[p2];
        result = (result << 8) | (*Data)[p1];
        return (result << 8) | (*Data)[pos];
    }
    UInt ReadSInt15(UInt pos, SInt *value) const;   // 0x0095DE70 (paged)
    UInt ReadUInt15(UInt pos, UInt *value) const;   // 0x0095E1D0 (paged)
    UInt ReadRawEdge(UInt pos, UByte *bytes) const; // 0x0095E230 (paged)
    UInt ReadEdge(UInt pos, SInt *edge) const;      // 0x0095F3D0 (paged)
    UInt ReadUInt30(UInt pos, UInt *v) const;       // 0x0095DEE0 (paged)

    UInt ReadUInt16fixlen(UInt pos) const
    {
        return (*Data)[pos] | ((*Data)[pos + 1] << 8);
    }

    SInt ReadSInt16fixlen(UInt pos) const
    {
        return SInt16(ReadUInt16fixlen(pos));
    }
};

template <class ContainerType> GFxPathDataEncoder<ContainerType>::GFxPathDataEncoder(ContainerType &data) : Data(&data)
{
}

template <class ContainerType>
GFxPathDataDecoder<ContainerType>::GFxPathDataDecoder(const ContainerType &data) : Data(&data)
{
}

template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt30(UInt pos, UInt *v) const
{
    UInt t = (*Data)[pos];
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (UInt((*Data)[pos + 1]) << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (UInt((*Data)[pos + 1]) << 6) | (UInt((*Data)[pos + 2]) << 14);
        return 3;
    default:
        *v = (t >> 2) | (UInt((*Data)[pos + 1]) << 6) | (UInt((*Data)[pos + 2]) << 14) | (UInt((*Data)[pos + 3]) << 22);
        return 4;
    }
}

#endif
