// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GCompoundShape.h"

static __forceinline int HasShapeEdge(UByte record, UByte endOfShape, UByte edgeMask)
{
    if (record == endOfShape)
        return 0;
    if (record & edgeMask)
        return 1;
    return 0;
}

static const UByte s_bitCountToBytes[33] = {0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
                                            3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4};

// Reads an unsigned integer of the given bit width from a bitstream context.
// FUNCTION: 0x00944A30
static UInt FUN_00944A30(GFxStreamContext *ctx, UInt bitcount)
{
    UInt curBit = ctx->CurBitIndex;
    UInt mask = (1 << (8 - curBit)) - 1;
    UInt bits = curBit + bitcount;
    UInt v;
    UInt shift;

    switch (s_bitCountToBytes[bitcount])
    {
    case 0:
        return 0;
    case 1:
        if (bits <= 8)
        {
            v = ctx->pData[ctx->CurByteIndex] & mask;
            shift = 8 - bits;
        }
        else
        {
            v = ((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1];
            ctx->CurByteIndex += 1;
            shift = 16 - bits;
        }
        break;
    case 2:
        if (bits <= 16)
        {
            v = ((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1];
            ctx->CurByteIndex += 1;
            shift = 16 - bits;
        }
        else
        {
            v = ((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                ctx->pData[ctx->CurByteIndex + 2];
            ctx->CurByteIndex += 2;
            shift = 24 - bits;
        }
        break;
    case 3:
        if (bits <= 24)
        {
            v = ((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                ctx->pData[ctx->CurByteIndex + 2];
            ctx->CurByteIndex += 2;
            shift = 24 - bits;
        }
        else
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 3;
            shift = 32 - bits;
        }
        break;
    case 4:
        if (bits <= 32)
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 4;
            shift = 32 - bits;
        }
        else
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 4;
            UInt rem = bits - 32;
            v = (v << rem) | (ctx->pData[ctx->CurByteIndex] >> (8 - rem));
            ctx->CurBitIndex = rem;
            return v;
        }
        break;
    default:
        v = 0;
        shift = 0;
        break;
    }

    if (shift != 0)
    {
        v >>= shift;
        ctx->CurBitIndex = 8 - shift;
    }
    else
    {
        ctx->CurByteIndex += 1;
        ctx->CurBitIndex = 0;
    }
    return v;
}

UInt Keep_Caller(GFxStreamContext *ctx, UInt n)
{
    return FUN_00944A30(ctx, n);
}

// FUNCTION: 0x00944BD0
GFxSwfPathData::PathsIterator::PathsIterator(const PathsIterator &other)
    : Stream(other.Stream), Fill0(other.Fill0), Fill1(other.Fill1), Line(other.Line), Record(other.Record),
      PathsCount(other.PathsCount), ShapesCount(other.ShapesCount), MoveX(other.MoveX), MoveY(other.MoveY),
      FillBase(other.FillBase), LineBase(other.LineBase), CurFillStylesNum(other.CurFillStylesNum),
      CurLineStylesNum(other.CurLineStylesNum), NumFillBits(other.NumFillBits), NumLineBits(other.NumLineBits),
      CurEdgesCount(other.CurEdgesCount), CurPathsCount(other.CurPathsCount), Ax(other.Ax), Ay(other.Ay), Cx(other.Cx),
      Cy(other.Cy), Dx(other.Dx), Dy(other.Dy), Sfactor(other.Sfactor), PathFlags(other.PathFlags)
{
}

// Signed bit-field read: sign-extends the unsigned value from its top bit.
static GINLINE SInt ReadSInt(GFxStreamContext &ctx, UInt bitcount)
{
    SInt32 v = (SInt32)FUN_00944A30(&ctx, bitcount);
    UInt mask = 1 << (bitcount - 1);
    if (mask & v)
        v |= (-1 << bitcount);
    return v;
}

// Decodes the next SWF shape record and advances the path iterator.
// Codegen notes (VC8 register colouring, see scratch notes): the function-scope stream pointer `in` is used by three
// reads only (move-bit count, line-style count, line-bit width); the other reads go through the member. The `mask`
// local in ReadSInt and the six edge-delta locals below are needed as named locals: the colouring tie-breaks follow
// the function's local-symbol count.
// FUNCTION: 0x00944C90
void GFxSwfPathData::PathsIterator::ReadNext()
{
    GFxStreamContext *in = &Stream;
    do
    {
        int typeFlagVar = Stream.ReadUInt1();
        if (typeFlagVar == 0)
        {
            int flagsVar = Stream.ReadUInt5();
            if (flagsVar == 0)
            {
                Record = Rec_EndOfShape;
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }
                break;
            }
            if (flagsVar & 0x01)
            {
                Record = Rec_NonEdge;
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                UInt numMoveBitsVar = in->ReadUInt5();
                MoveX = ReadSInt(Stream, numMoveBitsVar);
                MoveY = ReadSInt(Stream, numMoveBitsVar);
            }
            if ((flagsVar & 0x02) && NumFillBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                UInt styleVar = FUN_00944A30(&Stream, NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                Fill0 = styleVar;
            }
            if ((flagsVar & 0x04) && NumFillBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                int styleVar = FUN_00944A30(&Stream, NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                Fill1 = styleVar;
            }
            if ((flagsVar & 0x08) && NumLineBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                int styleVar = FUN_00944A30(&Stream, NumLineBits);
                if (styleVar > 0)
                {
                    styleVar += LineBase;
                }
                Line = styleVar;
            }
            if (flagsVar & 0x10)
            {
                Record = Rec_NewShape;

                if (CurPathsCount > 0)
                {
                    ++ShapesCount;
                    CurPathsCount = 0;
                }
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                Fill0 = Fill1 = Line = 0;

                Stream.Align();
                UInt fsnVar = Stream.ReadU8();
                if (fsnVar == 0xFF && PathFlags & Flags_HasExtendedFillNum)
                    fsnVar = Stream.ReadU16();
                UInt lsnVar = in->ReadU8();
                if (lsnVar == 0xFF)
                    lsnVar = Stream.ReadU16();
                FillBase = CurFillStylesNum;
                LineBase = CurLineStylesNum;
                CurFillStylesNum += fsnVar;
                CurLineStylesNum += lsnVar;

                NumFillBits = Stream.ReadUInt4();
                NumLineBits = in->ReadUInt4();
            }
        }
        else
        {
            int edgeFlagVar = Stream.ReadUInt1();
            ++CurEdgesCount;
            if (edgeFlagVar == 0)
            {
                UInt numbitsVar = 2 + Stream.ReadUInt4();
                SInt cxVar = ReadSInt(Stream, numbitsVar);
                Cx = cxVar;
                SInt cyVar = ReadSInt(Stream, numbitsVar);
                Cy = cyVar;
                SInt axVar = ReadSInt(Stream, numbitsVar);
                Ax = axVar;
                SInt ayVar = ReadSInt(Stream, numbitsVar);
                Ay = ayVar;

                Record = Rec_CurveEdge;
            }
            else
            {
                UInt numbitsVar = 2 + Stream.ReadUInt4();
                int lineFlagVar = Stream.ReadUInt1();

                Dx = 0, Dy = 0;
                if (lineFlagVar)
                {
                    SInt dxVar = ReadSInt(Stream, numbitsVar);
                    Dx = dxVar;
                    SInt dyVar = ReadSInt(Stream, numbitsVar);
                    Dy = dyVar;
                }
                else
                {
                    int vertFlagVar = Stream.ReadUInt1();
                    if (vertFlagVar == 0)
                    {
                        Dx = ReadSInt(Stream, numbitsVar);
                    }
                    else
                    {
                        Dy = ReadSInt(Stream, numbitsVar);
                    }
                }

                Record = Rec_StraightEdge;
            }
        }
    } while (0);
}

// FUNCTION: 0x00945810
inline __declspec(noinline) void GFxSwfPathData::EdgesIterator::GetMoveXY(Float *x, Float *y)
{
    *x = Float(pPathIter->MoveX);
    *y = Float(pPathIter->MoveY);
    if (pPathIter->PathFlags & 0x80)
    {
        *x = *x * pPathIter->Sfactor;
        *y = pPathIter->Sfactor * *y;
    }
}

void (GFxSwfPathData::EdgesIterator::*EmitGFxSwfPathData_GetMoveXY())(Float *, Float *)
{
    return &GFxSwfPathData::EdgesIterator::GetMoveXY;
}

// FUNCTION: 0x00945840
void GFxSwfPathData::EdgesIterator::GetEdge(Edge *out, bool midpoint)
{
    switch (pPathIter->Record)
    {
    case PathsIterator::Rec_CurveEdge:
        out->Cx = (float)(pPathIter->Cx + pPathIter->MoveX);
        out->Cy = (float)(pPathIter->Cy + pPathIter->MoveY);
        pPathIter->MoveX += pPathIter->Cx + pPathIter->Ax;
        pPathIter->MoveY += pPathIter->Cy + pPathIter->Ay;
        out->Ax = (float)pPathIter->MoveX;
        out->Ay = (float)pPathIter->MoveY;
        if (pPathIter->PathFlags & 0x80)
        {
            out->Cx = pPathIter->Sfactor * out->Cx;
            out->Cy = pPathIter->Sfactor * out->Cy;
            out->Ax = pPathIter->Sfactor * out->Ax;
            out->Ay = pPathIter->Sfactor * out->Ay;
        }
        out->Curve = true;
        ++EdgeIndex;
        pPathIter->ReadNext();
        return;
    case PathsIterator::Rec_StraightEdge:
        out->Ax = (float)(pPathIter->Dx + pPathIter->MoveX);
        out->Ay = (float)(pPathIter->Dy + pPathIter->MoveY);
        if (midpoint)
        {
            out->Cx = (float)(pPathIter->MoveX + pPathIter->Dx * 0.5);
            out->Cy = (float)(pPathIter->Dy * 0.5 + pPathIter->MoveY);
            if (pPathIter->PathFlags & 0x80)
            {
                out->Cx = pPathIter->Sfactor * out->Cx;
                out->Cy = pPathIter->Sfactor * out->Cy;
                out->Ax = pPathIter->Sfactor * out->Ax;
                out->Ay = pPathIter->Sfactor * out->Ay;
            }
            out->Curve = true;
        }
        else
        {
            if (pPathIter->PathFlags & 0x80)
            {
                out->Ax = pPathIter->Sfactor * out->Ax;
                out->Ay = pPathIter->Sfactor * out->Ay;
            }
            out->Curve = false;
        }
        pPathIter->MoveX += pPathIter->Dx;
        pPathIter->MoveY += pPathIter->Dy;
    }
    ++EdgeIndex;
    pPathIter->ReadNext();
}

// FUNCTION: 0x009459B0
void GFxSwfPathData::EdgesIterator::GetPlainEdge(PlainEdge *edge)
{
    SInt32 *point = edge->Data;
    switch (pPathIter->Record)
    {
    case PathsIterator::Rec_StraightEdge:
        *point++ = pPathIter->Dx;
        *point++ = pPathIter->Dy;
        pPathIter->MoveX += pPathIter->Dx;
        pPathIter->MoveY += pPathIter->Dy;
        break;
    case PathsIterator::Rec_CurveEdge:
        *point++ = pPathIter->Cx;
        *point++ = pPathIter->Cy;
        *point++ = pPathIter->Ax;
        *point++ = pPathIter->Ay;
        pPathIter->MoveX += pPathIter->Cx + pPathIter->Ax;
        pPathIter->MoveY += pPathIter->Cy + pPathIter->Ay;
        break;
    }
    edge->Size = point - edge->Data;
    ++EdgeIndex;
    pPathIter->ReadNext();
}

// FUNCTION: 0x00946A30
void GFxSwfPathData::PathsIterator::ReadNextEdge()
{
    while (!IsFinished())
    {
        ReadNext();
        if (Record != Rec_NonEdge)
            break;
    }
}

// FUNCTION: 0x00946A50
GFxSwfPathData::EdgesIterator::EdgesIterator(GFxSwfPathData::PathsIterator &athIterArg) : pPathIter(&athIterArg)
{
    EdgeIndex = 0;
    if (!(pPathIter->Record & PathsIterator::Rec_EdgeMask) && !pPathIter->IsFinished())
        pPathIter->ReadNextEdge();
}

// FUNCTION: 0x00946A80
UInt GFxSwfPathData::EdgesIterator::CalcEdgesCount()
{
    PlainEdge edge;
    while (HasShapeEdge(pPathIter->Record, PathsIterator::Rec_EndOfShape, PathsIterator::Rec_EdgeMask))
        GetPlainEdge(&edge);
    return EdgeIndex;
}

extern "C" void _ReadWriteBarrier();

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

// FUNCTION: 0x009475D0
void GFxSwfPathData::PathsIterator::SkipComplex()
{
    EdgesIterator edges(*this);
    while (!edges.IsFinished())
    {
        switch (Record)
        {
        case Rec_StraightEdge:
            MoveX += Dx;
            MoveY += Dy;
            break;
        case Rec_CurveEdge:
            MoveX += Cx + Ax;
            MoveY += Cy + Ay;
            break;
        }
        ++edges.EdgeIndex;
        ReadNext();
    }
}

// FUNCTION: 0x00947650
UInt GFxSwfPathData::PathsIterator::GetEdgesCount() const
{
    PathsIterator itVar(*this);
    return EdgesIterator(itVar).CalcEdgesCount();
}

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x00947680
UInt GFxSwfPathData::EdgesIterator::GetEdgesCount() const
{
    PathsIterator paths(*pPathIter);
    EdgesIterator edges(paths);
    return edges.CalcEdgesCount();
}

// FUNCTION: 0x0094A210
void GFxSwfPathData::PathsIterator::AddForTessellation(GCompoundShape *cs)
{
    EdgesIterator reader(*this);
    Float x, y;
    EdgesIterator::Edge edge;
    reader.GetMoveXY(&x, &y);
    cs->BeginPath((int)Fill0 - 1, (int)Fill1 - 1, (int)Line - 1, x, y);
    while (!reader.IsFinished())
    {
        reader.GetEdge(&edge, false);
        if (edge.Curve)
            cs->AddCurve(edge.Cx, edge.Cy, edge.Ax, edge.Ay);
        else
            cs->AddVertex(edge.Ax, edge.Ay);
    }
}
