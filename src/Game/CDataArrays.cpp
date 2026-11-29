#include "Gff4/FieldIds.h"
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

// The exe calls these template members out of line.
template <> void std::vector<int>::resize(size_type count);
template <> ECDynArray<int>::ECDynArray(unsigned int count);
template <> ECDynArray<int>::~ECDynArray();
template <> void *ECDynArray<int>::At(unsigned int index);
template <> unsigned int std::vector<float>::size() const;
template <> void std::vector<float>::resize(size_type count);
template <> ECDynArray<float>::ECDynArray(unsigned int count);
template <> ECDynArray<float>::~ECDynArray();
template <> void *ECDynArray<float>::At(unsigned int index);
template <> void std::vector<unsigned int>::resize(size_type count);
template <> ECDynArray<unsigned int>::ECDynArray(unsigned int count);
template <> ECDynArray<unsigned int>::~ECDynArray();
template <> void *ECDynArray<unsigned int>::At(unsigned int index);
template <> unsigned int std::vector<ECString>::size() const;
template <> void std::vector<ECString>::resize(size_type count);
template <> ECDynArray<ECString>::ECDynArray(unsigned int count);
template <> ECDynArray<ECString>::~ECDynArray();
template <> void *ECDynArray<ECString>::At(unsigned int index);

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

// FUNCTION: 0x00A59F10
Math::Vector4f *CDataArrays::GetVector(unsigned int index)
{
    if (vectors && index < vectors->size)
        return &(*vectors)[index];
    return reinterpret_cast<Math::Vector4f *>(const_cast<Vector3 *>(&Vector3::Zero()));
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

template <> void ECBase::ECDynArray<ECBase::ECString>::Clear(bool release);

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
