#pragma once
#include "Gff4/BlockRef.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FieldTypeCode.h"

// The scalar writers have out-of-line copies in several objects. VC8 also
// needs the definitions visible to reuse the value temporaries in
// PartyTacticEntry::WriteToSave (0x007AD880).
inline __declspec(noinline) void Gff4::Block::WriteByte(unsigned int offset, const unsigned char *value)
{
    data[offset] = *value;
}

// GFF4 fields are little-endian. The writer also accepts the low word of a 32-bit property ID.
template <class T> inline __declspec(noinline) void Gff4::Block::WriteUInt16(unsigned int offset, const T *value)
{
    memcpy(data + offset, value, sizeof(unsigned short));
}

inline __declspec(noinline) void Gff4::BlockRef::SetUInt8(unsigned int fieldId, const unsigned char &value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field != 0)
    {
        if (IsScalarField(field->typeWord, Gff4::kFieldTypeUint8))
        {
            block->WriteByte(GetFieldOffset(field) + blockOffset, &value);
        }
    }
}

template <class T> inline __declspec(noinline) void Gff4::BlockRef::SetUInt16(unsigned int fieldId, const T &value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field != 0)
    {
        if (IsScalarField(field->typeWord, Gff4::kFieldTypeUint16))
        {
            block->WriteUInt16(GetFieldOffset(field) + blockOffset, &value);
        }
    }
}
