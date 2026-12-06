// The original translation unit of the object 0x00A59E10..0x00A5C7F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Gff4/FieldIds.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"
#include "CDataArrays.h"
#include "Gff4/BlockRef.h"
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CResGFF.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "GraphicsStructures/Array.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"
#ifdef GetObject
#undef GetObject
#endif

using ECBase::ECDynArray;

using ECBase::ECString;

// Externally defined container members (keeps callers in pass 1).
template <> void *ECBase::ECDynArray<int>::At(unsigned int);
template <> void *ECBase::ECDynArray<float>::At(unsigned int);
template <> void *ECBase::ECDynArray<unsigned int>::At(unsigned int);
template <> void *ECBase::ECDynArray<ECBase::ECString>::At(unsigned int);
template <> void ECBase::ECDynArray<int>::Clear(bool);
template <> void ECBase::ECDynArray<float>::Clear(bool);
template <> void ECBase::ECDynArray<unsigned int>::Clear(bool);
template <> void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);

// The exe calls these template members out of line.
template __declspec(noinline) void std::vector<int>::resize(size_type count);

template __declspec(noinline) void std::vector<float>::resize(size_type count);

template __declspec(noinline) void std::vector<unsigned int>::resize(size_type count);

template __declspec(noinline) void std::vector<ECString>::resize(size_type count);

namespace
{
template <class T> __forceinline unsigned int ArraySize(ECDynArray<T> *array)
{
    if (array->RawFirst() == 0)
        return 0;
    return array->RawLast() - array->RawFirst();
}

template <class T> __forceinline T &ArrayElement(ECDynArray<T> *array, unsigned int index)
{
    if (array->RawFirst() != 0 && index < ArraySize(array))
    {
        if (!(index < ArraySize(array)))
            _invalid_parameter_noinfo();
        return array->RawFirst()[index];
    }
    return ECDynArray<T>::s_default;
}

__forceinline void AddSaveField(Gff4::Template &schema, unsigned int id, unsigned int type)
{
    schema.AddField(id, Gff4::FieldType(type));
}

} // namespace

#include "TintBlock.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "LocString.h"
#include <string.h>
#include <xmmintrin.h>

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)
{
    return field->offset;
}

static __forceinline Gff4::Field *Find(Gff4::BlockRef *ref, Gff4::TemplateView *out, unsigned int id)
{
    Gff4::File *file = ref->block->file;
    return file->GetTemplateViewRef(out, ref->offset)->FindFieldById(id);
}

static __forceinline unsigned int AddOffset(unsigned int a, unsigned int b)
{
    return a + b;
}

static __forceinline Gff4::File *PrepareListLayout(Gff4::Block *block, unsigned int &size, unsigned int &padding,
                                                   unsigned int &alignment)
{
    Gff4::File *file = block->file;
    alignment = padding = size = 0;
    return file;
}

static __forceinline void SetStructListRef(Gff4::BlockRef *result, Gff4::Block *block, unsigned int offset,
                                           unsigned int type)
{
    result->blockOffset = offset;
    result->block = block;
    result->offset = type;
}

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
    int result = Equals(other);
    return !result;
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
    memcpy((void *)(data = new Vector3f[other.capacity]), other.data, size * sizeof(*data));
    return *this;
}

} // namespace GraphicsStructures

// Folded with GraphicsStructures::Array<Vector3f>::operator= (0x00A59E50).
template <>
GraphicsStructures::Array<Math::Vector4f> &GraphicsStructures::Array<Math::Vector4f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    memcpy((void *)(data = reinterpret_cast<Math::Vector4f *>(new Vector3f[other.capacity])), other.data,
           size * sizeof(*data));
    return *this;
}

// FUNCTION: 0x00A59F10
Math::Vector4f *CDataArrays::GetVector(unsigned int index)
{
    if (vectors && index < vectors->size)
        return &(*vectors)[index];
    return reinterpret_cast<Math::Vector4f *>(
        const_cast<Vector3 *>(&reinterpret_cast<const Vector3 &>(Vector3f::Zero())));
}

// FUNCTION: 0x00A59F60
template <> GraphicsStructures::Array<Math::Vector4f>::Array(const Array &other)
{
    data = 0;
    *this = other;
}

// FUNCTION: 0x00A59F80
template <> GraphicsStructures::Array<Math::PointUA4f>::~Array()
{
    delete[] data;
}

// From src/Rendering/0x00A59FB0_GraphicsStructures_Array_SetCapacity.cpp
// FUNCTION: 0x00A59FB0
template <> void GraphicsStructures::Array<Math::PointUA4f>::SetCapacity(unsigned int n)
{
    Math::PointUA4f *old = data;
    capacity = n;
    data = new Math::PointUA4f[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        float *d = &data[i].x;
        float *s = &old[i].x;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// FUNCTION: 0x00A5A0B0
template <>
inline __declspec(noinline) void GraphicsStructures::Array<Math::PointUA4f>::PushBack(const Math::PointUA4f &value)
{
    if (size == capacity)
    {
        double grown = capacity != 0 ? (double)(float)capacity * 1.4140000343322754 : 16.0;
        SetCapacity((unsigned int)grown);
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
    memcpy((void *)data, other.data, size << 4);
    return *this;
}

// FUNCTION: 0x00A5A220
int CDataArrays::GetInteger(unsigned int index)
{
    if (integers && index < integers->Count())
        return *static_cast<int *>(integers->At(index));
    return 0;
}

// FUNCTION: 0x00A5A250
float CDataArrays::GetFloat(unsigned int index)
{
    if (floats && index < floats->Count())
        return *static_cast<float *>(floats->At(index));
    return 0.0f;
}

// FUNCTION: 0x00A5A280
int CDataArrays::GetFlag(unsigned int index)
{
    if (flags && index < flags->Count())
        return *static_cast<int *>(flags->At(index));
    return 0;
}

// FUNCTION: 0x00A5A2B0
int CDataArrays::GetObject(unsigned int index)
{
    if (objects && index < objects->Count())
        return *static_cast<unsigned int *>(objects->At(index));
    return -1;
}

// FUNCTION: 0x00A5A2E0
ECString *CDataArrays::GetString(unsigned int index)
{
    ECDynArray<ECString> *array = strings;
    if (array && array->RawFirstRef() != 0)
    {
        unsigned int count = static_cast<unsigned int>(array->RawLastRef() - array->RawFirstRef());
        if (index < count)
            return static_cast<ECString *>(array->At(index));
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
        if (ArraySize(other->flags) == ArraySize(flags))
        {
            unsigned int i = 0;
            while (i < ArraySize(flags))
            {
                if (ArrayElement(other->flags, i) != ArrayElement(flags, i))
                    return false;
                ++i;
            }
        }
    }
    if ((!other->floats && floats) || (other->floats && !floats))
        return false;
    if (other->floats && floats)
    {
        if (ArraySize(other->floats) == ArraySize(floats))
        {
            unsigned int i = 0;
            while (i < ArraySize(floats))
            {
                if (ArrayElement(other->floats, i) != ArrayElement(floats, i))
                    return false;
                ++i;
            }
        }
    }
    if ((!other->integers && integers) || (other->integers && !integers))
        return false;
    if (other->integers && integers)
    {
        if (ArraySize(other->integers) == ArraySize(integers))
        {
            unsigned int i = 0;
            while (i < ArraySize(integers))
            {
                if (ArrayElement(other->integers, i) != ArrayElement(integers, i))
                    return false;
                ++i;
            }
        }
    }
    if ((!other->objects && objects) || (other->objects && !objects))
        return false;
    if (other->objects && objects)
    {
        if (ArraySize(other->objects) == ArraySize(objects))
        {
            unsigned int i = 0;
            while (i < ArraySize(objects))
            {
                if (ArrayElement(other->objects, i) != ArrayElement(objects, i))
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
            for (unsigned int i = 0; i < ArraySize(strings); ++i)
            {
                // ECString::operator!=(ECString *) (0x004C0E50) takes its RHS by pointer.
                if (*static_cast<ECString *>(other->strings->At(i)) != static_cast<ECString *>(strings->At(i)))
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

// FUNCTION: 0x00A5A840
template <> GraphicsStructures::Array<Math::PointUA4f>::Array(const Array &other)
{
    data = 0;
    *this = other;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00A5A860
template <> Array<Math::PointUA4f>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

} // namespace GraphicsStructures

// From src/Resources/0x00A5A890_Gff4_BlockRef_SetListElementFloat.cpp
// FUNCTION: 0x00A5A890
void Gff4::BlockRef::SetListElementFloat(unsigned int index, float *value)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        Gff4::Field *f = (Gff4::Field *)child;
        f->StoreFloat(size * index + 4, value);
    }
}

// From src/Resources/0x00A5A8E0_Gff4_BlockRef_GetStructFieldRef.cpp
// FUNCTION: 0x00A5A8E0
void *Gff4::BlockRef::GetStructFieldRef(void *outBlockRef, unsigned int fieldId)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = (Gff4::Field *)view.FindFieldById(fieldId);
    if (field)
    {
        unsigned char neg = (unsigned char)((field->typeWord >> 31) & 1);
        if (neg)
        {
            unsigned int tw = field->typeWord & 0x7fffffff;
            unsigned int pos = GetFieldOffset(field) + blockOffset;
            Gff4::BlockRef *r = (Gff4::BlockRef *)outBlockRef;
            r->block = block;
            r->blockOffset = pos;
            r->offset = tw;
            return outBlockRef;
        }
    }
    Gff4::BlockRef *z = (Gff4::BlockRef *)outBlockRef;
    z->block = 0;
    z->blockOffset = 0;
    z->offset = 0;
    return outBlockRef;
}

// From src/Resources/0x00A5A960_Gff4_BlockRef_SetListElementVector4.cpp
// FUNCTION: 0x00A5A960
void Gff4::BlockRef::SetListElementVector4(unsigned int index, const void *vec4)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        Gff4::TypeWord tw(offset);
        unsigned int size = block->file->GetTypeSizeFwd(tw);
        child->WriteVector4At(size * index + 4, (float *)vec4);
    }
}

// FUNCTION: 0x00A5A9B0
void CDataArrays::SetVector(unsigned int index, Math::Vector4f *value)
{
    if (!vectors)
        vectors = new GraphicsStructures::Array<Math::Vector4f>(0);
    GraphicsStructures::Array<Math::Vector4f> *array = vectors;
    if (array)
    {
        if (index >= array->size)
            array->SetSize(index + 1);
        Math::Vector4f &destination = (*vectors)[index];
        destination.v = value->v;
    }
}

// FUNCTION: 0x00A5AA60
void CDataArrays::WriteToSave(void *resArg, unsigned int parent, void *blockArg)
{
    CResGFF *res = (CResGFF *)resArg;
    Gff4::BlockRef *block = (Gff4::BlockRef *)blockArg;
    // Keep serialization working storage together to preserve its stack layout.
    struct
    {
        int field;
        unsigned char unk4, unk5, unk6, byteValue;
        int unk8;
        Gff4::BlockRef floats, quaternions, integers, vectors, objects, strings, flags;
    } temporary;
    char list[20];
    int element;
    if (block->block)
    {
        block->GetStructFieldRef(&temporary.integers, 0x4101);
        ECBase::ECDynArray<int> *pa = integers;
        if (temporary.integers.block)
        {
            unsigned n = pa && pa->RawFirst() ? (unsigned)(pa->RawLast() - pa->RawFirst()) : 0;
            temporary.integers.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                int *v = &(*pa)[i];
                temporary.integers.SetListElementDword(i, v);
            }
        }
        block->GetStructFieldRef(&temporary.floats, 0x4102);
        ECBase::ECDynArray<float> *pb = floats;
        if (temporary.floats.block)
        {
            unsigned n = pb && pb->RawFirst() ? (unsigned)(pb->RawLast() - pb->RawFirst()) : 0;
            temporary.floats.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                float *v = &(*pb)[i];
                temporary.floats.SetListElementFloat(i, v);
            }
        }
        block->GetStructFieldRef(&temporary.flags, 0x4103);
        ECBase::ECDynArray<int> *pc = flags;
        if (temporary.flags.block)
        {
            unsigned n = pc && pc->RawFirst() ? (unsigned)(pc->RawLast() - pc->RawFirst()) : 0;
            temporary.flags.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                int *v = &(*pc)[i];
                temporary.byteValue = (unsigned char)*v;
                temporary.flags.SetListUInt8(i, &temporary.byteValue);
            }
        }
        block->GetStructFieldRef(&temporary.objects, 0x4104);
        ECBase::ECDynArray<unsigned> *pd = objects;
        if (temporary.objects.block)
        {
            unsigned n = pd && pd->RawFirst() ? (unsigned)(pd->RawLast() - pd->RawFirst()) : 0;
            temporary.objects.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                unsigned *v = &(*pd)[i];
                temporary.objects.SetListElementDword(i, (int *)v);
            }
        }
        block->GetStructFieldRef(&temporary.quaternions, 0x4107);
        GraphicsStructures::Array<Math::PointUA4f> *pe = quaternions;
        if (temporary.quaternions.block)
        {
            unsigned n = pe ? pe->size : 0;
            temporary.quaternions.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
                temporary.quaternions.SetListElementVector4(i, &(*pe)[i]);
        }
        block->GetStructFieldRef(&temporary.vectors, 0x4106);
        GraphicsStructures::Array<Math::Vector4f> *pf = vectors;
        if (temporary.vectors.block)
        {
            unsigned n = pf ? pf->size : 0;
            temporary.vectors.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
                temporary.vectors.SetListElementVector3(i, &(*pf)[i].x);
        }
        block->GetStructFieldRef(&temporary.strings, 0x4105);
        unsigned n;
        ECBase::ECDynArray<ECBase::ECString> *pg = strings;
        if (temporary.strings.block)
        {
            if (pg)
                n = pg->Count();
            else
                n = 0;
            temporary.strings.ResizeList(n);
            for (unsigned i = 0; i < n; ++i)
            {
                ECBase::ECString *v = &(*pg)[i];
                temporary.strings.SetListElementString(i, v);
            }
        }
    }
    else if (res)
    {
        res->AddStructField(&temporary.field, (void *)parent, "DataArray", 0);
        {
            ECBase::ECDynArray<int> *p = flags;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0)
            {
                res->AddList(list, &temporary.field, "BoolList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, list, 0x3434);
                    int *v = &(*p)[i];
                    res->WriteFieldBYTE(&element, (unsigned char)*v, "Value");
                }
            }
        }
        {
            ECBase::ECDynArray<float> *p = floats;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0)
            {
                res->AddList(list, &temporary.field, "FloatList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, list, 0x3434);
                    float *v = &(*p)[i];
                    res->WriteFieldFLOAT(&element, *v, "Value");
                }
            }
        }
        {
            ECBase::ECDynArray<int> *p = integers;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0)
            {
                res->AddList(list, &temporary.field, "IntList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, list, 0x3434);
                    int *v = &(*p)[i];
                    res->WriteFieldINT(&element, *v, "Value");
                }
            }
        }
        {
            ECBase::ECDynArray<unsigned> *p = objects;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0)
            {
                res->AddList(list, &temporary.field, "ObjectList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, list, 0x3434);
                    unsigned *v = &(*p)[i];
                    res->WriteFieldDWORD(&element, *v, "Value");
                }
            }
        }
        {
            GraphicsStructures::Array<Math::PointUA4f> *p = quaternions;
            if (p->size > 0)
            {
                res->AddList(list, &temporary.field, "QuatList");
                for (unsigned i = 0; i < p->size; ++i)
                {
                    res->AddListElement(&element, list, 0x3434);
                    res->WriteFieldFLOAT(&element, (*p)[i].x, "x");
                    res->WriteFieldFLOAT(&element, (*p)[i].y, "y");
                    res->WriteFieldFLOAT(&element, (*p)[i].z, "z");
                    res->WriteFieldFLOAT(&element, (*p)[i].w, "w");
                }
            }
        }
        {
            ECBase::ECDynArray<ECBase::ECString> *p = strings;
            if (p->RawFirst() && (unsigned)(p->RawLast() - p->RawFirst()) > 0)
            {
                res->AddList(list, &temporary.field, "StringList");
                for (unsigned i = 0; i < p->size(); ++i)
                {
                    res->AddListElement(&element, list, 0x3434);
                    ECBase::ECString *v = &(*p)[i];
                    res->WriteFieldCExoString(&element, *v, "Value");
                }
            }
        }
        {
            GraphicsStructures::Array<Math::Vector4f> *p = vectors;
            if (p->size > 0)
            {
                res->AddList(list, &temporary.field, "VectorList");
                for (unsigned i = 0; i < p->size; ++i)
                {
                    res->AddListElement(&element, list, 0x3434);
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
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadFloatAt(size * index + 4, TypeWord(offset));
    }
    return 0.0f;
}

static __forceinline unsigned int GetElementSize(unsigned int typeWord, Gff4::Block **block)
{
    return (*block)->file->GetTypeSizeFwd(Gff4::TypeWord(typeWord));
}

// FUNCTION: 0x00A5B330
Quaternion Gff4::BlockRef::GetListElementQuaternion(unsigned int index)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = GetElementSize(offset, &block);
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
    if (GraphicsStructures::Array<Math::Vector4f> *array = vectors)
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
        integers = new ECBase::ECDynArray<int>(*other.integers);
    if (other.floats != 0)
    {
        delete floats;
        floats = new ECBase::ECDynArray<float>(*other.floats);
    }
    if (other.flags != 0)
    {
        delete flags;
        flags = new ECBase::ECDynArray<int>(*other.flags);
    }
    if (other.objects != 0)
    {
        delete objects;
        objects = new ECBase::ECDynArray<unsigned int>(*other.objects);
    }
    if (other.strings != 0)
    {
        delete strings;
        strings = new ECBase::ECDynArray<ECBase::ECString>(*other.strings);
    }
    if (other.vectors != 0)
    {
        delete vectors;
        vectors = new GraphicsStructures::Array<Math::Vector4f>(*other.vectors);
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
        *static_cast<ECString *>(strings->At(index)) = *value;
    }
}

// Expose the out-of-line GraphicsStructures::Array::PushBack COMDAT bodies so
// VC8's intra-TU escape analysis sees that `quat` and `vec` do not escape.
template <>
inline __declspec(noinline) void GraphicsStructures::Array<Math::Vector4f>::PushBack(const Math::Vector4f &value)
{
    if (size == capacity)
    {
        unsigned int cap = capacity;
        double next = cap != 0 ? (float)cap * 1.414f : 16.0;
        SetCapacity((unsigned int)next);
    }
    Math::Vector4f *slot = data + size;
    ++size;
    slot->v = value.v;
}

static __forceinline void AppendInteger(ECBase::ECDynArray<int> &array, const int &value)
{
    array.push_back(value);
}

static __forceinline void AppendFloat(ECBase::ECDynArray<float> &array, const float &value)
{
    array.push_back(value);
}

template <class T> static __forceinline void ClearGraphicsArray(GraphicsStructures::Array<T> &array)
{
    array.size = 0;
}

// FUNCTION: 0x00A5BAD0
void CDataArrays::ReadFromSave(CResGFF *res, unsigned int parent, Gff4::BlockRef *block)
{
    int fieldRead;
    unsigned int dataStruct;
    unsigned int item;
    Math::PointUA4f quat;
    Math::Vector4f vec(0, 0, 0);
    if (block->block)
    {
        Gff4::BlockRef intList, floatList, flagList, objectList, stringList, vectorList, quatList;
        block->GetStructFieldRef(&intList, Gff4::FieldId::SavegameDataarrayInt);
        if (intList.block && intList.GetListCount() > 0)
        {
            if (!integers)
                integers = new ECBase::ECDynArray<int>(0);
            integers->Clear(false);
            unsigned int count = intList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                AppendInteger(*integers, intList.GetListElementDword(i));
        }

        block->GetStructFieldRef(&floatList, Gff4::FieldId::SavegameDataarrayFloat);
        if (floatList.block && floatList.GetListCount() > 0)
        {
            if (!floats)
                floats = new ECBase::ECDynArray<float>(0);
            floats->Clear(false);
            unsigned int count = floatList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                AppendFloat(*floats, floatList.GetListElementFloat(i));
        }

        block->GetStructFieldRef(&flagList, Gff4::FieldId::SavegameDataarrayBool);
        if (flagList.block && flagList.GetListCount() > 0)
        {
            if (!flags)
                flags = new ECBase::ECDynArray<int>(0);
            flags->Clear(false);
            unsigned int count = flagList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                flags->push_back(flagList.GetListElementByte(i));
        }

        block->GetStructFieldRef(&objectList, Gff4::FieldId::SavegameDataarrayOID);
        if (objectList.block && objectList.GetListCount() > 0)
        {
            if (!objects)
                objects = new ECBase::ECDynArray<unsigned int>(0);
            objects->Clear(false);
            unsigned int count = objectList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                objects->push_back(objectList.GetListElementDword(i));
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
                vectors = new GraphicsStructures::Array<Math::Vector4f>(0);
            ClearGraphicsArray(*vectors);
            unsigned int count = vectorList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Math::Vector4f result;
                vectors->PushBack(*static_cast<Math::Vector4f *>(vectorList.GetListElementVector3(&result.x, i)));
            }
        }

        block->GetStructFieldRef(&stringList, Gff4::FieldId::SavegameDataarrayString);
        if (stringList.block && stringList.GetListCount() > 0)
        {
            if (!strings)
                strings = new ECBase::ECDynArray<ECBase::ECString>(0);
            strings->Clear(false);
            unsigned int count = stringList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
                strings->push_back(stringList.GetListElementString(i));
        }
    }
    else if (res)
    {
        struct
        {
            unsigned int handle;
            CResGFF::Label label;
        } list;
        res->GetStruct(reinterpret_cast<int *>(&dataStruct), reinterpret_cast<unsigned int *>(parent), "DataArray");

        if (res->GetList(&list, &dataStruct, "BoolList") == 1)
        {
            ECBase::ECDynArray<int> *arr = flags;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->push_back(res->ReadFieldBYTE(&item, "Value", &fieldRead, 0));
            }
        }

        if (res->GetList(&list, &dataStruct, "FloatList") == 1)
        {
            ECBase::ECDynArray<float> *arr = floats;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->push_back(res->ReadFieldFLOAT(&item, "Value", &fieldRead, 0));
            }
        }

        // The legacy integer reader also looks up "FloatList" in the executable.
        if (res->GetList(&list, &dataStruct, "FloatList") == 1)
        {
            ECBase::ECDynArray<int> *arr = integers;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->push_back(res->ReadFieldINT(&item, "Value", &fieldRead, 0));
            }
        }

        if (res->GetList(&list, &dataStruct, "ObjectList") == 1)
        {
            ECBase::ECDynArray<unsigned int> *arr = objects;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->push_back(res->ReadFieldDWORD(&item, "Value", &fieldRead, 0));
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
            ECBase::ECDynArray<ECBase::ECString> *arr = strings;
            for (unsigned int i = 0; i < res->GetListCount(&list); ++i)
            {
                res->GetListElement(&item, &list, i);
                arr->push_back(res->ReadFieldCExoString(&item, "Value", &fieldRead, L""));
            }
        }

        if (res->GetList(&list, &dataStruct, "VectorList") == 1)
        {
            GraphicsStructures::Array<Math::Vector4f> *arr = vectors;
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
unsigned int CDataArrays::DefineSaveStruct(void *templateSet)
{
    Gff4::Template schema(0x31415444);
    AddSaveField(schema, 0x4101, 0x80000005);
    AddSaveField(schema, 0x4102, 0x80000008);
    AddSaveField(schema, 0x4103, 0x80000000);
    AddSaveField(schema, 0x4104, 0x80000004);
    AddSaveField(schema, 0x4105, 0x8000000e);
    AddSaveField(schema, 0x4106, 0x8000000a);
    AddSaveField(schema, 0x4107, 0x8000000d);
    return static_cast<Gff4::RootedFile *>(templateSet)->AddTemplate(&schema);
}
