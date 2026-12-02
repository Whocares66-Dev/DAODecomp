#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/MapAbstractionBuilder.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include <float.h>

extern const double DAT_00AE7FF0;

inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *valueRef, void *result)
{
    unsigned int local_8[2];
    if (result != 0)
    {
        Field *field = static_cast<Field *>(result);
        unsigned int idx = *reinterpret_cast<unsigned int *>(dataPtr + field->unk08);
        if (idx != 0xffffffff)
        {
            ImageHeader *header = *reinterpret_cast<ImageHeader **>(GetQword_0x0(local_8));
            char *data = reinterpret_cast<char *>(header) + header->dataBase;
            ListPointer *vr = static_cast<ListPointer *>(valueRef);
            vr->offset = idx;
            vr->data = data;
            return valueRef;
        }
    }
    ListPointer *vr = static_cast<ListPointer *>(valueRef);
    vr->data = 0;
    vr->offset = 0xffffffff;
    return valueRef;
}

inline __declspec(noinline) void *Gff4::StructReader::GetListReaderById(void *out, unsigned int id)
{
    TemplateView buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    MakeListReader(out, f);
    return out;
}

inline __declspec(noinline) Math::Vector4f *Gff4::StructReader::ReadFloatVector3(Math::Vector4f *out,
                                                                                 const void *fieldRef,
                                                                                 const Math::Vector4f &fallback)
{
    if (fieldRef != 0)
    {
        unsigned int imageInfo[2];
        Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(*GetQword_0x0(imageInfo));
        const Gff4::Field *field = static_cast<const Gff4::Field *>(fieldRef);
        const char *dataBase = reinterpret_cast<const char *>(header) + header->dataBase;
        int offset = dataPtr + field->unk08 - dataBase;
        Gff4::CopyFloatVector3(&out->x, dataBase, offset);
    }
    else
    {
        out->x = fallback.x;
        out->y = fallback.y;
        out->z = fallback.z;
    }
    return out;
}

static __forceinline unsigned int ReadDwordDef(Gff4::StructReader &reader, Gff4::Field *field, unsigned int fallback)
{
    return reader.ReadDword(field, &fallback);
}

static __forceinline float ReadFloatDef(Gff4::StructReader &reader, Gff4::Field *field, float fallback)
{
    return reader.ReadFloat(field, &fallback);
}

typedef Gff4::StructReader::ListPointer ListPointer;

template <class T> static __forceinline bool ListData(const ListPointer &list, T *&data, unsigned *count)
{
    if (!list.data || list.offset == ~0u)
        return false;
    data = reinterpret_cast<T *>(list.data + list.offset + 4);
    if (count)
        *count = *reinterpret_cast<unsigned *>(list.data + list.offset);
    return true;
}

template <class T>
static __forceinline bool ReadArrayInlZero(Gff4::StructReader &reader, Gff4::Field *field, T *&data, unsigned *count)
{
    ListPointer list;
    reader.MakeListReader(&list, field);
    *count = 0;
    return ListData(list, data, count);
}

template <class T>
static __forceinline bool ReadArrayInl(Gff4::StructReader &reader, Gff4::Field *field, T *&data, unsigned *count)
{
    ListPointer list;
    reader.MakeListReader(&list, field);
    return ListData(list, data, count);
}

template <class T>
static __forceinline bool ReadArrayById(Gff4::StructReader &reader, unsigned int id, T *&data, unsigned *count)
{
    ListPointer list;
    reader.GetListReaderById(&list, id);
    return ListData(list, data, count);
}

inline __declspec(noinline) Pathfinding::MapAbstractionBuilder::~MapAbstractionBuilder()
{
}

// FUNCTION: 0x00A48570
Pathfinding::AreaGridEntry::~AreaGridEntry()
{
    if (grid != 0)
    {
        delete grid;
        grid = 0;
    }
}
