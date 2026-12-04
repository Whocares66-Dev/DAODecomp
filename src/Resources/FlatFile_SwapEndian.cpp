// The original translation unit of the object 0x00A2A3F0..0x00A2A5F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Endian.h"
#include "Gff4/Field.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"

// GFF4 primitive field type codes (low 16 bits of a type word).
namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};
} // namespace

namespace Gff4
{
void __cdecl SwapMatrix4x4fArray(void *data, int count);
} // namespace Gff4

// FUNCTION: 0x00A2A3F0
void *Gff4::FlatRef::Set(FlatFile *file, unsigned int index, unsigned int offset)
{
    this->file = file;
    this->index = index;
    this->dataOffsetPtr = reinterpret_cast<unsigned char *>(offset);
    return this;
}

// FUNCTION: 0x00A2A410
Gff4::FlatRef *Gff4::FlatFile::GetRootRef(FlatRef *out)
{
    out->Set(this, 0, 0);
    return out;
}

namespace Gff4
{
// FUNCTION: 0x00A2A430
void __cdecl SwapPrimitiveArray(unsigned int type, void *data, int count)
{
    switch (type)
    {
    case kFieldTypeUint16:
        Endian::SwapUInt16Array(data, count);
        return;
    case kFieldTypeSint16:
        Endian::SwapWordArray(data, count);
        return;
    case kFieldTypeUint32:
        Endian::SwapUInt32Array(data, count);
        return;
    case kFieldTypeSint32:
        Endian::SwapDWordArray(data, count);
        return;
    case kFieldTypeUint64:
        Endian::SwapUInt64Array(data, count);
        return;
    case kFieldTypeSint64:
        Endian::SwapQWordArray(data, count);
        return;
    case kFieldTypeFloat32:
        Endian::SwapFloatArray(data, count);
        return;
    case kFieldTypeFloat64:
        Endian::SwapDoubleArray(data, count);
        return;
    case kFieldTypeVector3f:
        Endian::SwapVector3Array(data, count);
        return;
    case kFieldTypeVector4f:
        Endian::SwapVector4Array(data, count);
        return;
    case kFieldTypeQuaternionf:
        Endian::SwapVector4Array(data, count);
        return;
    case kFieldTypeColor4f:
        Endian::SwapColorArray(data, count);
        return;
    case kFieldTypeMatrix4x4f:
        SwapMatrix4x4fArray(data, count);
        return;
    case kFieldTypeString:
        Endian::SwapUInt32Array(data, count);
        return;
    case kFieldTypeTlkString:
        Endian::SwapUInt32Array(data, count * 2);
        return;
    }
}

} // namespace Gff4

// FUNCTION: 0x00A2A5B0
void Gff4::Field::SwapEndian()
{
    void *p = this;
    int n = 3;
    do
    {
        Endian::SwapUInt32(p);
        p = (char *)p + 4;
        n = n - 1;
    } while (n != 0);
}

// FUNCTION: 0x00A2A5E0
std::pair<Gff4::FlatFile *, unsigned> Gff4::FlatFile::GetBlockRef(unsigned offset)
{
    return std::pair<FlatFile *, unsigned>(this, offset);
}
