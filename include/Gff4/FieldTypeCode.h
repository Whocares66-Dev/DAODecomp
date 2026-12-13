#pragma once

namespace Gff4
{
// The low 16 bits of a primitive GFF4 field type word.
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

// Scalar setters ignore fields stored as lists, references or structs.
// VC8 emits the three flag tests in this order.
inline bool IsScalarField(unsigned int type, FieldTypeCode code)
{
    const bool isList = ((type >> 31) & 1) != 0;
    const bool isReference = ((type >> 29) & 1) != 0;
    const bool isStruct = ((type >> 30) & 1) != 0;
    return !isList && !isReference && !isStruct && (type & 0xffff) == code;
}
} // namespace Gff4
