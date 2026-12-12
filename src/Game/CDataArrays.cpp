// The original translation unit of the object 0x00A59E10..0x00A5C7F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "CDataArrays.h"
#include "CResGFF.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Gff4/Block.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "GraphicsStructures/Array.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include <string.h>
#include <vector>

#ifdef GetObject
#undef GetObject
#endif

using ECBase::ECDynArray;
using ECBase::ECString;

// The exe calls these template members out of line.
template __declspec(noinline) void std::vector<int>::resize(size_type count);
template __declspec(noinline) void std::vector<float>::resize(size_type count);
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type count);
template __declspec(noinline) void std::vector<ECString>::resize(size_type count);

// FUNCTION: 0x00A59E10
CDataArrays::CDataArrays()
{
    integers = 0;
    floats = 0;
    flags = 0;
    objects = 0;
    strings = 0;
    vectors = 0;
    quaternions = 0;
}

// FUNCTION: 0x00A59E30
int CDataArrays::NotEquals(const CDataArrays *other)
{
    return !Equals(other);
}

namespace GraphicsStructures
{
// FUNCTION: 0x00A59E50
template <> Array<Vector3f> &Array<Vector3f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    data = new Vector3f[other.capacity];
    memcpy(data, other.data, size * sizeof(*data));
    return *this;
}

} // namespace GraphicsStructures

// FUNCTION: 0x00A59F10
Math::Vector4f *CDataArrays::GetVector(unsigned int index)
{
    if (vectors && index < vectors->size)
        return reinterpret_cast<Math::Vector4f *>(&(*vectors)[index]);
    return reinterpret_cast<Math::Vector4f *>(const_cast<Vector3f *>(&Vector3f::Zero()));
}

// FUNCTION: 0x00A59F60 GraphicsStructures::Array<Vector3f>::Array

// FUNCTION: 0x00A59F80 GraphicsStructures::Array<Math::PointUA4f>::~Array

// From src/Rendering/0x00A59FB0_GraphicsStructures_Array_SetCapacity.cpp
// FUNCTION: 0x00A59FB0
template <> void GraphicsStructures::Array<Math::PointUA4f>::SetCapacity(unsigned int n)
{
    Math::PointUA4f *old = data;
    capacity = n;
    data = new Math::PointUA4f[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        Math::PointUA4f &dest = data[i];
        const Math::PointUA4f &source = old[i];
        dest.x = source.x;
        dest.y = source.y;
        dest.z = source.z;
        dest.w = source.w;
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// The header's generic PushBack compiles differently for this element type (the exe copies it member by member).
// FUNCTION: 0x00A5A0B0
template <>
inline __declspec(noinline) void GraphicsStructures::Array<Math::PointUA4f>::PushBack(const Math::PointUA4f &value)
{
    if (size == capacity)
    {
        double grown = capacity != 0 ? static_cast<float>(capacity) * 1.414f : 16.0;
        SetCapacity(static_cast<unsigned int>(grown));
    }
    Math::PointUA4f *dest = data + size;
    ++size;
    dest->x = value.x;
    dest->y = value.y;
    dest->z = value.z;
    dest->w = value.w;
}

// From src/Rendering/0x00A5A140_GraphicsStructures_Array_operator.cpp
// FUNCTION: 0x00A5A140
template <>
GraphicsStructures::Array<Math::PointUA4f> &GraphicsStructures::Array<Math::PointUA4f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    data = new Math::PointUA4f[other.capacity];
    memcpy(data, other.data, size * sizeof(*data));
    return *this;
}

// FUNCTION: 0x00A5A220
int CDataArrays::GetInteger(unsigned int index)
{
    if (integers && index < integers->Count())
        return *integers->At(index);
    return 0;
}

// FUNCTION: 0x00A5A250
float CDataArrays::GetFloat(unsigned int index)
{
    if (floats && index < floats->Count())
        return *floats->At(index);
    return 0.0f;
}

// FUNCTION: 0x00A5A280
int CDataArrays::GetFlag(unsigned int index)
{
    if (flags && index < flags->Count())
        return *flags->At(index);
    return 0;
}

// FUNCTION: 0x00A5A2B0
int CDataArrays::GetObject(unsigned int index)
{
    if (objects && index < objects->Count())
        return *objects->At(index);
    return -1;
}

// FUNCTION: 0x00A5A2E0
ECString *CDataArrays::GetString(unsigned int index)
{
    ECDynArray<ECString> *array = strings;
    if (array)
    {
        unsigned int count = array->Count();
        if (index < count)
            return array->At(index);
    }
    static ECString s_emptyString;
    return &s_emptyString;
}

// Exe quirk: for every array field (flags..quaternions), when both pointers are
// non-null with unequal lengths the exe skips the loop and falls through as equal.
// FUNCTION: 0x00A5A3A0
int CDataArrays::Equals(const CDataArrays *other)
{
    if ((!other->flags && flags) || (other->flags && !flags))
        return false;
    if (other->flags && flags)
    {
        if (other->flags->InlineSize() == flags->InlineSize())
        {
            unsigned int i = 0;
            while (i < flags->InlineSize())
            {
                if ((*other->flags)[i] != (*flags)[i])
                    return false;
                ++i;
            }
        }
    }
    if ((!other->floats && floats) || (other->floats && !floats))
        return false;
    if (other->floats && floats)
    {
        if (other->floats->InlineSize() == floats->InlineSize())
        {
            unsigned int i = 0;
            while (i < floats->InlineSize())
            {
                if ((*other->floats)[i] != (*floats)[i])
                    return false;
                ++i;
            }
        }
    }
    if ((!other->integers && integers) || (other->integers && !integers))
        return false;
    if (other->integers && integers)
    {
        if (other->integers->InlineSize() == integers->InlineSize())
        {
            unsigned int i = 0;
            while (i < integers->InlineSize())
            {
                if ((*other->integers)[i] != (*integers)[i])
                    return false;
                ++i;
            }
        }
    }
    if ((!other->objects && objects) || (other->objects && !objects))
        return false;
    if (other->objects && objects)
    {
        if (other->objects->InlineSize() == objects->InlineSize())
        {
            unsigned int i = 0;
            while (i < objects->InlineSize())
            {
                if ((*other->objects)[i] != (*objects)[i])
                    return false;
                ++i;
            }
        }
    }
    if ((!other->strings && strings) || (other->strings && !strings))
        return false;
    if (other->strings && strings)
    {
        ECDynArray<ECString> *theirStrings = other->strings;
        unsigned int ourSize = strings->size();
        unsigned int theirSize = theirStrings->size();
        if (theirSize == ourSize)
        {
            for (unsigned int i = 0; i < strings->InlineSize(); ++i)
            {
                // ECString::operator!=(ECString *) (0x004C0E50) takes its RHS by pointer.
                if (*other->strings->At(i) != strings->At(i))
                    return false;
            }
        }
    }
    if ((!other->vectors && vectors) || (other->vectors && !vectors))
        return false;
    if (other->vectors && vectors && other->vectors->size == vectors->size)
    {
        for (unsigned int i = 0; i < vectors->size; ++i)
        {
            if (Vector3::NotEquals(reinterpret_cast<Vector3 *>(&(*other->vectors)[i]),
                                   reinterpret_cast<Vector3 *>(&(*vectors)[i])))
                return false;
        }
    }
    if ((!other->quaternions && quaternions) || (other->quaternions && !quaternions))
        return false;
    if (other->quaternions && quaternions && other->quaternions->size == quaternions->size)
    {
        for (unsigned int i = 0; i < quaternions->size; ++i)
        {
            if (Math::VectorUA4f::NotEquals4(&(*other->quaternions)[i].x, &(*quaternions)[i].x))
                return false;
        }
    }
    return true;
}

// FUNCTION: 0x00A5A840 GraphicsStructures::Array<Math::PointUA4f>::Array(const GraphicsStructures::Array<Math::PointUA4f> &)

// FUNCTION: 0x00A5A860 GraphicsStructures::Array<Math::PointUA4f>::Array(unsigned int)

// From src/Resources/0x00A5A890_Gff4_BlockRef_SetListElementFloat.cpp
// FUNCTION: 0x00A5A890
void Gff4::BlockRef::SetListElementFloat(unsigned int index, const float &value)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        Gff4::Field *f = (Gff4::Field *)child;
        f->StoreFloat(size * index + 4, &value);
    }
}

// From src/Resources/0x00A5A8E0_Gff4_BlockRef_GetStructFieldRef.cpp
// FUNCTION: 0x00A5A8E0
Gff4::BlockRef *Gff4::BlockRef::GetStructFieldRef(Gff4::BlockRef *outBlockRef, unsigned int fieldId)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(fieldId);
    if (field)
    {
        unsigned char listFlag = static_cast<unsigned char>((field->typeWord >> 31) & 1);
        if (listFlag)
        {
            unsigned int tw = field->typeWord & 0x7fffffff;
            unsigned int pos = GetFieldOffset(field) + blockOffset;
            outBlockRef->block = block;
            outBlockRef->blockOffset = pos;
            outBlockRef->offset = tw;
            return outBlockRef;
        }
    }
    outBlockRef->block = 0;
    outBlockRef->blockOffset = 0;
    outBlockRef->offset = 0;
    return outBlockRef;
}

// From src/Resources/0x00A5A960_Gff4_BlockRef_SetListElementVector4.cpp
// FUNCTION: 0x00A5A960
void Gff4::BlockRef::SetListElementVector4(unsigned int index, const float *vec4)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        child->WriteVector4At(size * index + 4, vec4);
    }
}

// FUNCTION: 0x00A5A9B0
void CDataArrays::SetVector(unsigned int index, Math::Vector4f *value)
{
    if (!vectors)
        vectors = new GraphicsStructures::Array<Vector3f>(0);
    GraphicsStructures::Array<Vector3f> *array = vectors;
    if (array)
    {
        if (index >= array->size)
            array->SetSize(index + 1);
        Vector3f &destination = (*vectors)[index];
        destination.simd = value->v;
    }
}

// FUNCTION: 0x00A5AA60
void CDataArrays::WriteToSave(CResGFF *res, unsigned int *parent, Gff4::BlockRef *block)
{
    // Keep serialization working storage together to preserve its stack layout.
    struct
    {
        unsigned int field;
        unsigned char unk4, unk5, unk6, byteValue;
        int unk8;
        Gff4::BlockRef floats, quaternions, integers, vectors, objects, strings, flags;
    } temporary;
    CResGFF::ListRef list;
    unsigned int element;
    if (block->block)
    {
        block->GetStructFieldRef(&temporary.integers, Gff4::FieldId::SavegameDataarrayInt);
        ECDynArray<int> *integerValues = integers;
        if (temporary.integers.block)
        {
            unsigned n = integerValues ? integerValues->Count() : 0;
            temporary.integers.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                temporary.integers.SetListElementDword(i, &(*integerValues)[i]);
            }
        }
        block->GetStructFieldRef(&temporary.floats, Gff4::FieldId::SavegameDataarrayFloat);
        ECDynArray<float> *floatValues = floats;
        if (temporary.floats.block)
        {
            unsigned n = floatValues ? floatValues->Count() : 0;
            temporary.floats.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                temporary.floats.SetListElementFloat(i, (*floatValues)[i]);
            }
        }
        block->GetStructFieldRef(&temporary.flags, Gff4::FieldId::SavegameDataarrayBool);
        ECDynArray<int> *flagValues = flags;
        if (temporary.flags.block)
        {
            unsigned n = flagValues ? flagValues->Count() : 0;
            temporary.flags.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                temporary.byteValue = static_cast<unsigned char>((*flagValues)[i]);
                temporary.flags.SetListUInt8(i, temporary.byteValue);
            }
        }
        block->GetStructFieldRef(&temporary.objects, Gff4::FieldId::SavegameDataarrayOID);
        ECDynArray<unsigned> *objectIds = objects;
        if (temporary.objects.block)
        {
            unsigned n = objectIds ? objectIds->Count() : 0;
            temporary.objects.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                unsigned *v = &(*objectIds)[i];
                temporary.objects.SetListElementDword(i, (int *)v);
            }
        }
        block->GetStructFieldRef(&temporary.quaternions, Gff4::FieldId::SavegameDataarrayQuaternion);
        GraphicsStructures::Array<Math::PointUA4f> *quaternionValues = quaternions;
        if (temporary.quaternions.block)
        {
            unsigned n = quaternionValues ? quaternionValues->size : 0;
            temporary.quaternions.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
                temporary.quaternions.SetListElementVector4(i, &(*quaternionValues)[i].x);
        }
        block->GetStructFieldRef(&temporary.vectors, Gff4::FieldId::SavegameDataarrayVector);
        GraphicsStructures::Array<Vector3f> *vectorValues = vectors;
        if (temporary.vectors.block)
        {
            unsigned n = vectorValues ? vectorValues->size : 0;
            temporary.vectors.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
                temporary.vectors.SetListElementVector3(i, &(*vectorValues)[i].x);
        }
        block->GetStructFieldRef(&temporary.strings, Gff4::FieldId::SavegameDataarrayString);
        ECDynArray<ECString> *stringValues = strings;
        if (temporary.strings.block)
        {
            unsigned n = stringValues ? stringValues->Count() : 0;
            temporary.strings.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                temporary.strings.SetListElementString(i, &(*stringValues)[i]);
            }
        }
    }
    else if (res)
    {
        res->AddStructField(&temporary.field, parent, "DataArray", 0);
        {
            ECDynArray<int> *p = flags;
            if (p->RawFirst() && p->Count() > 0)
            {
                res->AddList(&list, &temporary.field, "BoolList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, &list, 0x3434);
                    int *v = &(*p)[i];
                    res->WriteFieldBYTE(&element, static_cast<unsigned char>(*v), "Value");
                }
            }
        }
        {
            ECDynArray<float> *p = floats;
            if (p->RawFirst() && p->Count() > 0)
            {
                res->AddList(&list, &temporary.field, "FloatList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, &list, 0x3434);
                    float *v = &(*p)[i];
                    res->WriteFieldFLOAT(&element, *v, "Value");
                }
            }
        }
        {
            ECDynArray<int> *p = integers;
            if (p->RawFirst() && p->Count() > 0)
            {
                res->AddList(&list, &temporary.field, "IntList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, &list, 0x3434);
                    int *v = &(*p)[i];
                    res->WriteFieldINT(&element, *v, "Value");
                }
            }
        }
        {
            ECDynArray<unsigned> *p = objects;
            if (p->RawFirst() && p->Count() > 0)
            {
                res->AddList(&list, &temporary.field, "ObjectList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, &list, 0x3434);
                    unsigned *v = &(*p)[i];
                    res->WriteFieldDWORD(&element, *v, "Value");
                }
            }
        }
        {
            GraphicsStructures::Array<Math::PointUA4f> *p = quaternions;
            if (p->size > 0)
            {
                res->AddList(&list, &temporary.field, "QuatList");
                for (unsigned i = 0; i < p->size; ++i)
                {
                    res->AddListElement(&element, &list, 0x3434);
                    res->WriteFieldFLOAT(&element, (*p)[i].x, "x");
                    res->WriteFieldFLOAT(&element, (*p)[i].y, "y");
                    res->WriteFieldFLOAT(&element, (*p)[i].z, "z");
                    res->WriteFieldFLOAT(&element, (*p)[i].w, "w");
                }
            }
        }
        {
            ECDynArray<ECString> *p = strings;
            if (p->RawFirst() && p->Count() > 0)
            {
                res->AddList(&list, &temporary.field, "StringList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, &list, 0x3434);
                    ECString *v = &(*p)[i];
                    res->WriteFieldCExoString(&element, *v, "Value");
                }
            }
        }
        {
            GraphicsStructures::Array<Vector3f> *p = vectors;
            if (p->size > 0)
            {
                res->AddList(&list, &temporary.field, "VectorList");
                for (unsigned i = 0; i < p->size; ++i)
                {
                    res->AddListElement(&element, &list, 0x3434);
                    res->WriteFieldFLOAT(&element, (*p)[i].x, "x");
                    res->WriteFieldFLOAT(&element, (*p)[i].y, "y");
                    res->WriteFieldFLOAT(&element, (*p)[i].z, "z");
                }
            }
        }
    }
}

// From src/Resources/0x00A5B2D0_Gff4_BlockRef_GetListElementFloat.cpp
// FUNCTION: 0x00A5B2D0
float Gff4::BlockRef::GetListElementFloat(unsigned int index)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadFloatAt(size * index + 4, TypeWord(offset));
    }
    return 0.0f;
}

static inline unsigned int GetElementSize(unsigned int typeWord, Gff4::Block *const &block)
{
    return block->file->GetTypeSizeFwd(Gff4::TypeWord(typeWord));
}

// FUNCTION: 0x00A5B330
Quaternion Gff4::BlockRef::GetListElementQuaternion(unsigned int index)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = GetElementSize(offset, block);
        index = size * index + 4;
        return child->ReadQuaternionChecked(index, TypeWord(offset));
    }
    return Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: 0x00A5B3B0
CDataArrays::~CDataArrays()
{
    if (ECDynArray<int> *array = integers)
    {
        delete array;
        integers = 0;
    }
    if (ECDynArray<float> *array = floats)
    {
        delete array;
        floats = 0;
    }
    if (ECDynArray<int> *array = flags)
    {
        delete array;
        flags = 0;
    }
    if (ECDynArray<unsigned int> *array = objects)
    {
        delete array;
        objects = 0;
    }
    if (ECDynArray<ECString> *array = strings)
    {
        delete array;
        strings = 0;
    }
    if (GraphicsStructures::Array<Vector3f> *array = vectors)
    {
        delete array;
        vectors = 0;
    }
    if (GraphicsStructures::Array<Math::PointUA4f> *array = quaternions)
    {
        delete array;
        quaternions = 0;
    }
}

// FUNCTION: 0x00A5B4A0
CDataArrays::CDataArrays(const CDataArrays &other)
{
    integers = 0;
    floats = 0;
    flags = 0;
    objects = 0;
    strings = 0;
    vectors = 0;
    quaternions = 0;
    if (other.integers != 0)
        integers = new ECDynArray<int>(*other.integers);
    if (other.floats != 0)
    {
        delete floats;
        floats = new ECDynArray<float>(*other.floats);
    }
    if (other.flags != 0)
    {
        delete flags;
        flags = new ECDynArray<int>(*other.flags);
    }
    if (other.objects != 0)
    {
        delete objects;
        objects = new ECDynArray<unsigned int>(*other.objects);
    }
    if (other.strings != 0)
    {
        delete strings;
        strings = new ECDynArray<ECString>(*other.strings);
    }
    if (other.vectors != 0)
    {
        delete vectors;
        vectors = new GraphicsStructures::Array<Vector3f>(*other.vectors);
    }
    if (other.quaternions != 0)
    {
        delete quaternions;
        quaternions = new GraphicsStructures::Array<Math::PointUA4f>(*other.quaternions);
    }
}

// FUNCTION: 0x00A5B710
void CDataArrays::SetInteger(unsigned int index, int value)
{
    if (!integers)
        integers = new ECDynArray<int>(0);
    if (integers)
    {
        if (index >= integers->Count())
            integers->resize(index + 1);
        (*integers)[index] = value;
    }
}

// FUNCTION: 0x00A5B7D0
void CDataArrays::SetFloat(unsigned int index, float value)
{
    if (!floats)
        floats = new ECDynArray<float>(0);
    if (floats)
    {
        if (index >= floats->Count())
            floats->resize(index + 1);
        (*floats)[index] = value;
    }
}

// FUNCTION: 0x00A5B890
void CDataArrays::SetFlag(unsigned int index, int value)
{
    if (!flags)
        flags = new ECDynArray<int>(0);
    if (flags)
    {
        if (index >= flags->Count())
            flags->resize(index + 1);
        (*flags)[index] = value;
    }
}

// FUNCTION: 0x00A5B950
void CDataArrays::SetObject(unsigned int index, int value)
{
    if (!objects)
        objects = new ECDynArray<unsigned int>(0);
    if (objects)
    {
        if (index >= objects->Count())
            objects->resize(index + 1);
        (*objects)[index] = value;
    }
}

// FUNCTION: 0x00A5BA10
void CDataArrays::SetString(unsigned int index, const ECString *value)
{
    if (!strings)
        strings = new ECDynArray<ECString>(0);
    if (strings)
    {
        if (index >= strings->Count())
            strings->resize(index + 1);
        *strings->At(index) = *value;
    }
}

template <class T> static inline void ClearGraphicsArray(GraphicsStructures::Array<T> &array)
{
    array.size = 0;
}

// FUNCTION: 0x00A5BAD0
void CDataArrays::ReadFromSave(CResGFF *res, unsigned int *parent, Gff4::BlockRef *block)
{
    int fieldRead;
    unsigned int dataStruct;
    unsigned int item;
    Math::PointUA4f quat;
    Vector3f vec(0, 0, 0);
    if (block->block)
    {
        Gff4::BlockRef intList, floatList, flagList, objectList, stringList, vectorList, quatList;
        block->GetStructFieldRef(&intList, Gff4::FieldId::SavegameDataarrayInt);
        if (intList.block && intList.GetListCount() > 0)
        {
            if (!integers)
                integers = new ECDynArray<int>(0);
            integers->Clear(false);
            unsigned int count = intList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                integers->Add(intList.GetListElementDword(i));
        }

        block->GetStructFieldRef(&floatList, Gff4::FieldId::SavegameDataarrayFloat);
        if (floatList.block && floatList.GetListCount() > 0)
        {
            if (!floats)
                floats = new ECDynArray<float>(0);
            floats->Clear(false);
            unsigned int count = floatList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                floats->Add(floatList.GetListElementFloat(i));
        }

        block->GetStructFieldRef(&flagList, Gff4::FieldId::SavegameDataarrayBool);
        if (flagList.block && flagList.GetListCount() > 0)
        {
            if (!flags)
                flags = new ECDynArray<int>(0);
            flags->Clear(false);
            unsigned int count = flagList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                flags->Add(flagList.GetListElementByte(i));
        }

        block->GetStructFieldRef(&objectList, Gff4::FieldId::SavegameDataarrayOID);
        if (objectList.block && objectList.GetListCount() > 0)
        {
            if (!objects)
                objects = new ECDynArray<unsigned int>(0);
            objects->Clear(false);
            unsigned int count = objectList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                objects->Add(objectList.GetListElementDword(i));
        }

        block->GetStructFieldRef(&quatList, Gff4::FieldId::SavegameDataarrayQuaternion);
        if (quatList.block && quatList.GetListCount() > 0)
        {
            if (!quaternions)
                quaternions = new GraphicsStructures::Array<Math::PointUA4f>(0);
            ClearGraphicsArray(*quaternions);
            unsigned int count = quatList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                quaternions->PushBack(reinterpret_cast<const Math::PointUA4f &>(
                    static_cast<const Quaternion &>(quatList.GetListElementQuaternion(i))));
        }

        block->GetStructFieldRef(&vectorList, Gff4::FieldId::SavegameDataarrayVector);
        if (vectorList.block && vectorList.GetListCount() > 0)
        {
            if (!vectors)
                vectors = new GraphicsStructures::Array<Vector3f>(0);
            ClearGraphicsArray(*vectors);
            unsigned int count = vectorList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Math::Vector4f result;
                vectors->PushBack(reinterpret_cast<const Vector3f &>(*vectorList.GetListElementVector3(&result, i)));
            }
        }

        block->GetStructFieldRef(&stringList, Gff4::FieldId::SavegameDataarrayString);
        if (stringList.block && stringList.GetListCount() > 0)
        {
            if (!strings)
                strings = new ECDynArray<ECString>(0);
            strings->Clear(false);
            unsigned int count = stringList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                strings->push_back(stringList.GetListElementString(i));
        }
    }
    else if (res)
    {
        CResGFF::ListRef list;
        res->GetStruct(&dataStruct, parent, "DataArray");

        if (res->GetList(&list, &dataStruct, "BoolList") == 1)
        {
            ECDynArray<int> *arr = flags;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->Add(res->ReadFieldBYTE(&item, "Value", &fieldRead, 0));
            }
        }

        if (res->GetList(&list, &dataStruct, "FloatList") == 1)
        {
            ECDynArray<float> *arr = floats;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->Add(res->ReadFieldFLOAT(&item, "Value", &fieldRead, 0));
            }
        }

        // The legacy integer reader also looks up "FloatList" in the executable.
        if (res->GetList(&list, &dataStruct, "FloatList") == 1)
        {
            ECDynArray<int> *arr = integers;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->Add(res->ReadFieldINT(&item, "Value", &fieldRead, 0));
            }
        }

        if (res->GetList(&list, &dataStruct, "ObjectList") == 1)
        {
            ECDynArray<unsigned int> *arr = objects;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->Add(res->ReadFieldDWORD(&item, "Value", &fieldRead, 0));
            }
        }

        if (res->GetList(&list, &dataStruct, "QuatList") == 1)
        {
            GraphicsStructures::Array<Math::PointUA4f> *arr = quaternions;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                quat.x = res->ReadFieldFLOAT(&item, "x", &fieldRead, 0);
                quat.y = res->ReadFieldFLOAT(&item, "y", &fieldRead, 0);
                quat.z = res->ReadFieldFLOAT(&item, "z", &fieldRead, 0);
                quat.w = res->ReadFieldFLOAT(&item, "w", &fieldRead, 0);
                arr->PushBack(quat);
            }
        }

        if (res->GetList(&list, &dataStruct, "StringList") == 1)
        {
            ECDynArray<ECString> *arr = strings;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->push_back(res->ReadFieldCExoString(&item, "Value", &fieldRead, L""));
            }
        }

        if (res->GetList(&list, &dataStruct, "VectorList") == 1)
        {
            GraphicsStructures::Array<Vector3f> *arr = vectors;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                vec.x = res->ReadFieldFLOAT(&item, "x", &fieldRead, 0);
                vec.y = res->ReadFieldFLOAT(&item, "y", &fieldRead, 0);
                vec.z = res->ReadFieldFLOAT(&item, "z", &fieldRead, 0);
                arr->PushBack(vec);
            }
        }
    }
}

// FUNCTION: 0x00A5C6D0
unsigned int CDataArrays::DefineSaveStruct(Gff4::RootedFile *templateSet)
{
    Gff4::Template schema(0x31415444);
    AddField(schema, Gff4::FieldId::SavegameDataarrayInt, 0x80000005);
    AddField(schema, Gff4::FieldId::SavegameDataarrayFloat, 0x80000008);
    AddField(schema, Gff4::FieldId::SavegameDataarrayBool, 0x80000000);
    AddField(schema, Gff4::FieldId::SavegameDataarrayOID, 0x80000004);
    AddField(schema, Gff4::FieldId::SavegameDataarrayString, 0x8000000e);
    AddField(schema, Gff4::FieldId::SavegameDataarrayVector, 0x8000000a);
    AddField(schema, Gff4::FieldId::SavegameDataarrayQuaternion, 0x8000000d);
    return templateSet->AddTemplate(&schema);
}
