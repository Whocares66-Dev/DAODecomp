#include "gfx/GFxConstShapeNoStyles.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

static __forceinline unsigned ReadPathNibble(GFxStreamContext &stream, unsigned startBit)
{
    unsigned value;
    switch (startBit)
    {
    case 0:
        value = stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 4;
        stream.CurBitIndex = 4;
        break;
    case 1:
        value = (stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 3) & 15;
        stream.CurBitIndex = 5;
        break;
    case 2:
        value = (stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 2) & 15;
        stream.CurBitIndex = 6;
        break;
    case 3:
        value = (stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 1) & 15;
        stream.CurBitIndex = 7;
        break;
    case 4:
        value = stream.pData[stream.CurByteIndex] & 15;
        stream.CurBitIndex = 0;
        ++stream.CurByteIndex;
        break;
    case 5:
        value = ((stream.pData[stream.CurByteIndex] & 7) << 1) | (stream.pData[stream.CurByteIndex + 1] >> 7);
        stream.CurBitIndex = 1;
        ++stream.CurByteIndex;
        break;
    case 6:
        value = ((stream.pData[stream.CurByteIndex] & 3) << 2) | (stream.pData[stream.CurByteIndex + 1] >> 6);
        stream.CurBitIndex = 2;
        ++stream.CurByteIndex;
        break;
    case 7:
        value = ((stream.pData[stream.CurByteIndex] & 1) << 3) | (stream.pData[stream.CurByteIndex + 1] >> 5);
        stream.CurBitIndex = 3;
        ++stream.CurByteIndex;
        break;
    default:
        value = 0;
    }
    return value;
}

// Initializes a shape path reader and advances to the first record.
// From src/ThirdParty_Scaleform/0x00947220_FUN_00947220.cpp
// FUNCTION: 0x00947220
GFxSwfPathData::PathsIterator::PathsIterator(const GFxShapeBase *shape)
{
    // A pointer to the protected member lets the reader access the native path buffer.
    struct PathAccess : GFxConstShapeNoStyles
    {
        static __forceinline const UByte *ReadPaths(const GFxConstShapeNoStyles *shape)
        {
            return shape->*(&PathAccess::pPaths);
        }
    };
    pShapeDef = static_cast<const GFxConstShapeNoStyles *>(shape);
    Stream.pData = PathAccess::ReadPaths(pShapeDef);
    Stream.DataSize = -1;
    Stream.CurByteIndex = 0;
    Stream.CurBitIndex = 0;
    _ReadWriteBarrier();
    Record = Rec_None;
    if (Stream.pData)
    {
        _ReadWriteBarrier();
        unsigned char header = Stream.pData[Stream.CurByteIndex];
        ++Stream.CurByteIndex;
        _ReadWriteBarrier();
        PathFlags = header;
        if (shape->Flags2C & GFxShapeBase::Flags_Sfactor20)
        {
            PathFlags |= 0x80;
            Sfactor = 0.05f;
        }
        else
        {
            Sfactor = 1.0f;
        }
        Stream.CurByteIndex += ((PathFlags >> 3) & 3) + 1;
        _ReadWriteBarrier();
        if (PathFlags & 1)
        {
            int offset = static_cast<volatile UPInt &>(Stream.CurByteIndex);
            unsigned short value = (Stream.pData[offset + 1] << 8) | Stream.pData[offset];
            Stream.CurByteIndex = offset + 2;
            CurFillStylesNum = value;
        }
        else
        {
            CurFillStylesNum = 0;
        }
        _ReadWriteBarrier();
        unsigned startBit;
        if (PathFlags & 2)
        {
            unsigned short value = (Stream.pData[Stream.CurByteIndex + 1] << 8) | Stream.pData[Stream.CurByteIndex];
            Stream.CurByteIndex += 2;
            CurLineStylesNum = value;
            FillBase = 0;
            LineBase = 0;
            _ReadWriteBarrier();
            startBit = Stream.CurBitIndex;
        }
        else
        {
            CurLineStylesNum = 0;
            FillBase = 0;
            LineBase = 0;
            _ReadWriteBarrier();
            startBit = Stream.CurBitIndex;
        }
        NumFillBits = ReadPathNibble(Stream, startBit);
        NumLineBits = ReadPathNibble(Stream, Stream.CurBitIndex);
        MoveY = 0;
        MoveX = 0;
        CurEdgesCount = 0;
        CurPathsCount = 0;
        Line = 0;
        Fill1 = 0;
        Fill0 = 0;
        ReadNextEdge();
    }
    else
    {
        PathFlags = 0;
        CurLineStylesNum = 0;
        Sfactor = 1.0f;
        CurFillStylesNum = 0;
        LineBase = 0;
        FillBase = 0;
        NumLineBits = 0;
        NumFillBits = 0;
        MoveY = 0;
        MoveX = 0;
        CurEdgesCount = 0;
        CurPathsCount = 0;
        Line = 0;
        Fill1 = 0;
        Fill0 = 0;
        ShapesCount = 0;
        PathsCount = 0;
        Record = Rec_EndOfShape;
    }
}
