#pragma once
#include "Gff4/StructReader.h"
#include "Gff4/FileHeader.h"
#include "Math/Vector4f.h"

inline __declspec(noinline) Math::Vector4f *Gff4::StructReader::ReadFloatVector3(Math::Vector4f *out,
                                                                                 const Gff4::Field *field,
                                                                                 const float *fallback)
{
    if (field != 0)
    {
        Gff4::ImageView imageInfo;
        Gff4::FileHeader *header = GetQword_0x0(&imageInfo)->data;
        const char *dataBase = reinterpret_cast<const char *>(header) + header->dataOffset;
        int offset = dataPtr + field->offset - dataBase;
        Gff4::CopyFloatVector3(&out->x, dataBase, offset);
    }
    else
    {
        out->x = fallback[0];
        out->y = fallback[1];
        out->z = fallback[2];
    }
    return out;
}
