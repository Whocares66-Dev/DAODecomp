#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxLinkFn.h"
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include <intrin.h>
#include <new>
#include "OC3Ent/Face/FxNullLinkFn.h"
#include "OC3Ent/Face/FxLinearLinkFn.h"
#include "OC3Ent/Face/FxQuadraticLinkFn.h"
#include "OC3Ent/Face/FxCubicLinkFn.h"
#include "OC3Ent/Face/FxSqrtLinkFn.h"
#include "OC3Ent/Face/FxNegateLinkFn.h"
#include "OC3Ent/Face/FxInverseLinkFn.h"
#include "OC3Ent/Face/FxOneClampLinkFn.h"
#include "OC3Ent/Face/FxConstantLinkFn.h"
#include "OC3Ent/Face/FxCorrectiveLinkFn.h"
#include "OC3Ent/Face/FxClampedLinearLinkFn.h"

namespace OC3Ent
{
namespace Face
{

static __forceinline unsigned int *AllocateWordStorage(unsigned length)
{
    if (length == 0)
        return 0;
    return static_cast<unsigned int *>(FxAlloc(length * sizeof(unsigned int)));
}

template <> __forceinline FxArray<unsigned int>::FxArray(unsigned length)
{
    data = AllocateWordStorage(length);
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<unsigned int>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> __forceinline FxArray<float>::FxArray(const unsigned int &reserve, ReserveStorage)
{
    unsigned n = reserve;
    data = AllocateArrayStorage<float>(n);
    capacity = n;
    count = 0;
}

template <> __forceinline FxArray<float>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <> __forceinline FxArray<FxLinkFn::Param>::FxArray(const unsigned int &reserve, ReserveStorage)
{
    if (reserve == 0)
        data = 0;
    else
        data = static_cast<FxLinkFn::Param *>(FxAlloc(reserve * sizeof(*data)));
    capacity = reserve;
    count = 0;
}

template <class T> static __forceinline void FxConstruct(T *where)
{
    new (where) T(0u);
}

static FxObject *ReturnNullObject()
{
    return 0;
}

FxLinkFn *FindLinkFunction(const FxName &name);

template <> __forceinline FxArray<FxLinkFn *>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxLinkFn *));
    data = 0;
    count = 0;
    capacity = 0;
}

typedef OC3Ent::Face::FxArray<FxLinkFn *> FxLinkFnArray;

FxLinkFnArray *g_fxLinkFnRegistry;

template <class T> __forceinline void FxSwapVal(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T> __forceinline void FxClearArray(OC3Ent::Face::FxArray<T> &arr)
{
    OC3Ent::Face::FxArray<T> empty;
    empty.data = 0;
    empty.capacity = 0;
    empty.count = 0;
    FxSwapVal(arr.data, empty.data);
    FxSwapVal(arr.capacity, empty.capacity);
    FxSwapVal(arr.count, empty.count);
}

template <class T> __forceinline void FxDestroy(T *p)
{
    if (p)
        p->~T();
}

extern FxClass *g_fxNamedObjectClass;

FxClass *g_fxLinkFnClass;
FxClass *CreateFxLinkFnClass();

template <> __declspec(noalias) void FxArray<FxLinkFn *>::PushBack(FxLinkFn *const &);

FxClass *g_fxNullLinkFnClass;
FxClass *g_fxLinearLinkFnClass;
FxClass *g_fxQuadraticLinkFnClass;
FxClass *g_fxCubicLinkFnClass;
FxClass *g_fxSqrtLinkFnClass;
FxClass *g_fxNegateLinkFnClass;
FxClass *g_fxInverseLinkFnClass;
FxClass *g_fxOneClampLinkFnClass;
FxClass *g_fxConstantLinkFnClass;
FxClass *g_fxCorrectiveLinkFnClass;
FxClass *g_fxClampedLinearLinkFnClass;

FxClass *CreateFxLinkFnClass();
FxClass *CreateFxNullLinkFnClass();
FxClass *CreateFxLinearLinkFnClass();
FxClass *CreateFxQuadraticLinkFnClass();
FxClass *CreateFxCubicLinkFnClass();
FxClass *CreateFxSqrtLinkFnClass();
FxClass *CreateFxNegateLinkFnClass();
FxClass *CreateFxInverseLinkFnClass();
FxClass *CreateFxOneClampLinkFnClass();
FxClass *CreateFxConstantLinkFnClass();
FxClass *CreateFxCorrectiveLinkFnClass();
FxClass *CreateFxClampedLinearLinkFnClass();

static __forceinline void RegisterLinkFunction(FxLinkFn *p)
{
    if (p)
    {
        FindLinkFunction(p->name);
        g_fxLinkFnRegistry->PushBack(p);
    }
}

// FUNCTION: 0x00A10880
void CopyConstructNamedValue(FxAnim::NamedValue *destination, const FxAnim::NamedValue &source)
{
    new (destination) FxAnim::NamedValue(source);
}

// FUNCTION: 0x00A108E0
template <> void FxArray<FxAnim::NamedValue>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArrayStorage<FxAnim::NamedValue> temp(n);
        while (temp.count < count)
        {
            const FxAnim::NamedValue *source = data + temp.count;
            FxAnim::NamedValue *destination = temp.data + temp.count;
            new (destination) FxAnim::NamedValue(*source);
            ++temp.count;
        }
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
}

// FUNCTION: 0x00A109D0
template <> void FxArray<FxAnim::NamedValue>::PushBack(const FxAnim::NamedValue &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArrayStorage<FxAnim::NamedValue> temp(newCapacity);
        while (temp.count < count)
        {
            const FxAnim::NamedValue *source = data + temp.count;
            FxAnim::NamedValue *destination = temp.data + temp.count;
            new (destination) FxAnim::NamedValue(*source);
            ++temp.count;
        }
        CopyConstructNamedValue(temp.data + temp.count, value);
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
    else
    {
        CopyConstructNamedValue(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A10B20
template <> void FxArray<unsigned int>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

// The link parameters' growth: the same word-array code, folded into 0x00A10B20.
template <> void FxArray<float>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

// FUNCTION: 0x00A10B90
template <> FxArchive &FxArray<unsigned int>::Serialize(FxArchive &input)
{
    FxArchive *archive = &input;
    if (archive->GetArchiveVersion() < 1700 && archive->IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        archive->operator<<(version.value);
    }
    unsigned length = count;
    archive->operator<<(length);
    if (archive->mode == 4)
        goto save;
    if (archive->mode == 2)
        goto save;
    if (archive->mode == 3)
    {
    save:
        archive->SerializePODArray(data, length);
        return input;
    }
    {
        FxArray pending(length);
        archive->SerializePODArray(pending.data, length);
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        count = length;
    }
    return input;
}

// The executable folds these pointer-sized element instantiations with 0x00A10B20.
template <> void FxArray<FxLinkFn *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> void FxArray<FxClass *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> void FxArray<FxObject *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> __declspec(noalias) void FxArray<FxLinkFn *>::PushBack(FxLinkFn *const &value)
{
    FxPushBackPointer(*this, value);
}

// Folded with FxArray<unsigned int>::Serialize at 0x00A10B90.
template <> FxArchive &FxArray<float>::Serialize(FxArchive &input)
{
    FxArchive *archive = &input;
    if (archive->GetArchiveVersion() < 1700 && archive->IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        archive->operator<<(version.value);
    }
    unsigned length = count;
    archive->operator<<(length);
    if (archive->mode == 4)
        goto save;
    if (archive->mode == 2)
        goto save;
    if (archive->mode == 3)
    {
    save:
        archive->SerializePODArray(data, length);
        return input;
    }
    {
        FxArray pending(length, reserveStorage);
        archive->SerializePODArray(pending.data, length);
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        count = length;
    }
    return input;
}

// Folded with FxArray<FxAnim::NamedValue>::Clear at 0x00A0CCF0.
template <> FxArray<FxLinkFn::Param>::~FxArray()
{
    FxLinkFn::Param *end = data + count;
    for (FxLinkFn::Param *element = data; element != end; ++element)
        if (element)
            element->name.~FxName();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// Folded with FxArray<FxAnim::NamedValue>::Reserve at 0x00A108E0.
template <> void FxArray<FxLinkFn::Param>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArray temp(n, reserveStorage);
        while (temp.count < count)
        {
            const FxLinkFn::Param *source = data + temp.count;
            FxLinkFn::Param *destination = temp.data + temp.count;
            new (destination) FxLinkFn::Param(*source);
            ++temp.count;
        }
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
}

inline __declspec(noinline) void CopyConstructLinkFnParam(FxLinkFn::Param *destination, const FxLinkFn::Param &source)
{
    new (destination) FxLinkFn::Param(source);
}

// Folded with FxArray<FxAnim::NamedValue>::PushBack at 0x00A109D0.
template <> void FxArray<FxLinkFn::Param>::PushBack(const FxLinkFn::Param &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity, reserveStorage);
        while (temp.count < count)
        {
            const FxLinkFn::Param *source = data + temp.count;
            FxLinkFn::Param *destination = temp.data + temp.count;
            new (destination) FxLinkFn::Param(*source);
            ++temp.count;
        }
        CopyConstructLinkFnParam(temp.data + temp.count, value);
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
    else
    {
        CopyConstructLinkFnParam(data + count, value);
        ++count;
    }
}

FxClass *FUN_00A0DBC0(const FxName &name);

// Serializes a node pointer using its archive index and type name.
// FUNCTION: 0x00A11620
FxArchive &FUN_00A11620(FxArchive &archive, FxFaceGraphNode *&node)
{
    FxArchive *ar = &archive;
    if (ar->IsLoading())
    {
        unsigned index = -1;
        ar->operator<<(index);
        if (index != -1)
        {
            FxFaceGraphNode *found = static_cast<FxFaceGraphNode *>(ar->GetObject(index));
            if (found)
            {
                node = found;
                return *ar;
            }

            FxClass *item;
            if (ar->GetArchiveVersion() >= 0x640)
            {
                FxName name;
                archive << name;
                item = FUN_00A0DBC0(name);
            }
            else
            {
                FxArray<char> text;
                reinterpret_cast<FxString &>(text).Serialize(&archive);
                char *str = text.data;
                if (!str)
                {
                    str = static_cast<char *>(FxAlloc(16));
                    unsigned oldCapacity = text.capacity;
                    text.data = str;
                    text.capacity = 16;
                    text.count = 0;
                    FxFree(0, oldCapacity);
                }
                str[text.count] = '\0';
                FxName name(str);
                item = FUN_00A0DBC0(name);
            }

            unsigned version;
            ar->operator<<(version);
            if (item)
            {
                FxFaceGraphNode *obj = static_cast<FxFaceGraphNode *>(item->ConstructObject());
                if (obj)
                {
                    obj->Serialize(archive);
                    node = obj;
                    ar->AddObject(obj, index);
                }
            }
        }
        else
        {
            node = 0;
        }
    }
    else
    {
        if (node)
        {
            bool missing = ar->FindObject(node) == -1;
            unsigned index = ar->AddObject(node, -1);
            ar->operator<<(index);
            if (missing)
            {
                FxName name(node->vf00()->GetName());
                unsigned version = node->vf00()->GetSize();
                (archive << name).operator<<(version);
                node->Serialize(archive);
            }
        }
        else
        {
            unsigned index = -1;
            ar->operator<<(index);
        }
    }
    return *ar;
}

// FUNCTION: 0x00A118E0
FxArchive &FxLinkFnParameters::Serialize(FxArchive &archive, FxArray<float> &parameters)
{
    unsigned short version = archive.SerializeClassVersion("FxLinkFnParameters", 1, 1);
    parameters.Serialize(archive);
    if (archive.IsLoading() && version < 1)
    {
        FxFaceGraphNode *node = 0;
        FUN_00A11620(archive, node);
        if (node)
            delete node;
    }
    return archive;
}

// FUNCTION: 0x00A11950
FxLinkFn::FxLinkFn() : params(0u), unk20(0)
{
}

// FUNCTION: 0x00A119B0 OC3Ent::Face::FxLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A119D0
FxNullLinkFn::FxNullLinkFn(const char *name) : description(" This link function type has been deprecated. ", -1)
{
    SetName(name);
}

// FUNCTION: 0x00A11A70 OC3Ent::Face::FxNullLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A11A90
FxLinearLinkFn::FxLinearLinkFn() : description(" y = m * x + b ", -1)
{
    {
        FxName linkName("linear");
        SetName(linkName);
    }
    extraParams.Reserve(2);
    {
        Param param = {"m", 1.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"b", 0.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11BA0 OC3Ent::Face::FxLinearLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A11BC0
FxQuadraticLinkFn::FxQuadraticLinkFn() : description(" y = a * x ^2 ", -1)
{
    {
        FxName linkName("quadratic");
        SetName(linkName);
    }
    {
        Param param = {"a", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11C90 OC3Ent::Face::FxQuadraticLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A11CB0
FxCubicLinkFn::FxCubicLinkFn() : description(" y = a * x ^3 ", -1)
{
    {
        FxName linkName("cubic");
        SetName(linkName);
    }
    {
        Param param = {"a", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11D80 OC3Ent::Face::FxCubicLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A11DA0
FxSqrtLinkFn::FxSqrtLinkFn() : description(" y = a * sqrt( x ) ", -1)
{
    {
        FxName linkName("square root");
        SetName(linkName);
    }
    {
        Param param = {"a", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A11E70 OC3Ent::Face::FxSqrtLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A11E90
FxNegateLinkFn::FxNegateLinkFn() : description(" y = - x ", -1)
{
    FxName linkName("negate");
    SetName(linkName);
}

// FUNCTION: 0x00A11F30 OC3Ent::Face::FxNegateLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A11F50
FxInverseLinkFn::FxInverseLinkFn() : description(" y = 1 / x ", -1)
{
    FxName linkName("inverse");
    SetName(linkName);
}

// FUNCTION: 0x00A11FF0 OC3Ent::Face::FxInverseLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A12010
FxOneClampLinkFn::FxOneClampLinkFn() : description(" y = [1 if x <= 1] or [1 / x if x > 1) ", -1)
{
    FxName linkName("oneclamp");
    SetName(linkName);
}

// FUNCTION: 0x00A120B0 OC3Ent::Face::FxOneClampLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A120D0
FxConstantLinkFn::FxConstantLinkFn() : description(" y = c ", -1)
{
    {
        FxName linkName("constant");
        SetName(linkName);
    }
    {
        Param param = {"c", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A121A0 OC3Ent::Face::FxConstantLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A121C0
FxCorrectiveLinkFn::FxCorrectiveLinkFn() : description(" x corrects for y ", -1)
{
    {
        FxName linkName("corrective");
        SetName(linkName);
    }
    {
        Param param = {"Correction Factor", 1.0f};
        extraParams.PushBack(param);
    }
    unk20 = 1;
}

// FUNCTION: 0x00A122A0 OC3Ent::Face::FxCorrectiveLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A122C0
FxClampedLinearLinkFn::FxClampedLinearLinkFn() : description(" y = m * x ", -1)
{
    {
        FxName linkName("clamped linear");
        SetName(linkName);
    }
    extraParams.Reserve(4);
    {
        Param param = {"m", 1.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"clampx", 0.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"clampy", 0.0f};
        extraParams.PushBack(param);
    }
    {
        Param param = {"clampdir", 1.0f};
        extraParams.PushBack(param);
    }
}

// FUNCTION: 0x00A12430 OC3Ent::Face::FxClampedLinearLinkFn::`scalar deleting destructor'

// FUNCTION: 0x00A10CA0
FxLinkFn::~FxLinkFn()
{
}

// FUNCTION: 0x00A10D20
FxClass *FxLinkFn::vf00()
{
    FxClass *type = g_fxLinkFnClass;
    if (!type)
        g_fxLinkFnClass = type = CreateFxLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10D40
void FxLinkFn::vf04()
{
    FxClass *type = g_fxLinkFnClass;
    if (!type)
        g_fxLinkFnClass = type = CreateFxLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A10D60
inline FxString &FxLinkFn::vf18(unsigned int index)
{
    return params.data[index].name.GetAsString();
}

// FUNCTION: 0x00A10D80
inline float FxLinkFn::vf1C(unsigned int index)
{
    return params.data[index].value;
}

// FUNCTION: 0x00A10D90
FxNullLinkFn::~FxNullLinkFn()
{
}

// FUNCTION: 0x00A10E10
FxClass *FxNullLinkFn::vf00()
{
    FxClass *type = g_fxNullLinkFnClass;
    if (!type)
        g_fxNullLinkFnClass = type = CreateFxNullLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10E30
void FxNullLinkFn::vf04()
{
    FxClass *type = g_fxNullLinkFnClass;
    if (!type)
        g_fxNullLinkFnClass = type = CreateFxNullLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A10E50
FxLinearLinkFn::~FxLinearLinkFn()
{
}

// FUNCTION: 0x00A10ED0
FxClass *FxLinearLinkFn::vf00()
{
    FxClass *type = g_fxLinearLinkFnClass;
    if (!type)
        g_fxLinearLinkFnClass = type = CreateFxLinearLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10EF0
void FxLinearLinkFn::vf04()
{
    FxClass *type = g_fxLinearLinkFnClass;
    if (!type)
        g_fxLinearLinkFnClass = type = CreateFxLinearLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A10F10
FxQuadraticLinkFn::~FxQuadraticLinkFn()
{
}

// FUNCTION: 0x00A10F90
FxClass *FxQuadraticLinkFn::vf00()
{
    FxClass *type = g_fxQuadraticLinkFnClass;
    if (!type)
        g_fxQuadraticLinkFnClass = type = CreateFxQuadraticLinkFnClass();
    return type;
}

// FUNCTION: 0x00A10FB0
void FxQuadraticLinkFn::vf04()
{
    FxClass *type = g_fxQuadraticLinkFnClass;
    if (!type)
        g_fxQuadraticLinkFnClass = type = CreateFxQuadraticLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A10FD0
FxCubicLinkFn::~FxCubicLinkFn()
{
}

// FUNCTION: 0x00A11050
inline float FxCubicLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

// FUNCTION: 0x00A11060
FxClass *FxCubicLinkFn::vf00()
{
    FxClass *type = g_fxCubicLinkFnClass;
    if (!type)
        g_fxCubicLinkFnClass = type = CreateFxCubicLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11080
void FxCubicLinkFn::vf04()
{
    FxClass *type = g_fxCubicLinkFnClass;
    if (!type)
        g_fxCubicLinkFnClass = type = CreateFxCubicLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A110A0
FxSqrtLinkFn::~FxSqrtLinkFn()
{
}

// FUNCTION: 0x00A11130
FxClass *FxSqrtLinkFn::vf00()
{
    FxClass *type = g_fxSqrtLinkFnClass;
    if (!type)
        g_fxSqrtLinkFnClass = type = CreateFxSqrtLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11150
void FxSqrtLinkFn::vf04()
{
    FxClass *type = g_fxSqrtLinkFnClass;
    if (!type)
        g_fxSqrtLinkFnClass = type = CreateFxSqrtLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11170
FxNegateLinkFn::~FxNegateLinkFn()
{
}

// FUNCTION: 0x00A111F0
inline FxString &FxNegateLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// FUNCTION: 0x00A11210
FxClass *FxNegateLinkFn::vf00()
{
    FxClass *type = g_fxNegateLinkFnClass;
    if (!type)
        g_fxNegateLinkFnClass = type = CreateFxNegateLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11230
void FxNegateLinkFn::vf04()
{
    FxClass *type = g_fxNegateLinkFnClass;
    if (!type)
        g_fxNegateLinkFnClass = type = CreateFxNegateLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11250
FxInverseLinkFn::~FxInverseLinkFn()
{
}

// FUNCTION: 0x00A112D0
FxClass *FxInverseLinkFn::vf00()
{
    FxClass *type = g_fxInverseLinkFnClass;
    if (!type)
        g_fxInverseLinkFnClass = type = CreateFxInverseLinkFnClass();
    return type;
}

// FUNCTION: 0x00A112F0
void FxInverseLinkFn::vf04()
{
    FxClass *type = g_fxInverseLinkFnClass;
    if (!type)
        g_fxInverseLinkFnClass = type = CreateFxInverseLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11310
FxOneClampLinkFn::~FxOneClampLinkFn()
{
}

// FUNCTION: 0x00A11390
inline const FxString &FxOneClampLinkFn::vf10() const
{
    return description;
}

// FUNCTION: 0x00A113A0
FxClass *FxOneClampLinkFn::vf00()
{
    FxClass *type = g_fxOneClampLinkFnClass;
    if (!type)
        g_fxOneClampLinkFnClass = type = CreateFxOneClampLinkFnClass();
    return type;
}

// FUNCTION: 0x00A113C0
void FxOneClampLinkFn::vf04()
{
    FxClass *type = g_fxOneClampLinkFnClass;
    if (!type)
        g_fxOneClampLinkFnClass = type = CreateFxOneClampLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A113E0
FxConstantLinkFn::~FxConstantLinkFn()
{
}

// FUNCTION: 0x00A11460
FxClass *FxConstantLinkFn::vf00()
{
    FxClass *type = g_fxConstantLinkFnClass;
    if (!type)
        g_fxConstantLinkFnClass = type = CreateFxConstantLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11480
void FxConstantLinkFn::vf04()
{
    FxClass *type = g_fxConstantLinkFnClass;
    if (!type)
        g_fxConstantLinkFnClass = type = CreateFxConstantLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A114A0
FxCorrectiveLinkFn::~FxCorrectiveLinkFn()
{
}

// FUNCTION: 0x00A11520
FxClass *FxCorrectiveLinkFn::vf00()
{
    FxClass *type = g_fxCorrectiveLinkFnClass;
    if (!type)
        g_fxCorrectiveLinkFnClass = type = CreateFxCorrectiveLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11540
void FxCorrectiveLinkFn::vf04()
{
    FxClass *type = g_fxCorrectiveLinkFnClass;
    if (!type)
        g_fxCorrectiveLinkFnClass = type = CreateFxCorrectiveLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A11560
FxClampedLinearLinkFn::~FxClampedLinearLinkFn()
{
}

// FUNCTION: 0x00A115E0
FxClass *FxClampedLinearLinkFn::vf00()
{
    FxClass *type = g_fxClampedLinearLinkFnClass;
    if (!type)
        g_fxClampedLinearLinkFnClass = type = CreateFxClampedLinearLinkFnClass();
    return type;
}

// FUNCTION: 0x00A11600
void FxClampedLinearLinkFn::vf04()
{
    FxClass *type = g_fxClampedLinearLinkFnClass;
    if (!type)
        g_fxClampedLinearLinkFnClass = type = CreateFxClampedLinearLinkFnClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A10120
FxClass *CreateFxLinkFnClass()
{
    return new FxClass("FxLinkFn", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A101B0
void __fastcall DestroyLinkFunctionName(FxName *name)
{
    name->~FxName();
}

// FUNCTION: 0x00A101C0
FxLinkFn *FindLinkFunction(const FxName &name)
{
    if (g_fxLinkFnRegistry)
    {
        unsigned int count = g_fxLinkFnRegistry->count;
        for (unsigned int i = 0; i < count; ++i)
        {
            FxName &current = g_fxLinkFnRegistry->data[i]->name;
            if (current == name)
                return g_fxLinkFnRegistry->data[i];
        }
    }
    return 0;
}

// FUNCTION: 0x00A10230
int GetLinkFunctionType(const FxName &name)
{
    FxLinkFn *function = FindLinkFunction(name);
    if (function)
        return function->vf20();
    return -1;
}

// FUNCTION: 0x00A10250
FxClass *CreateFxNullLinkFnClass()
{
    return new FxClass("FxNullLinkFn", 0, g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxNullLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A102E0
FxClass *CreateFxLinearLinkFnClass()
{
    return new FxClass("FxLinearLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxLinearLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10370
FxClass *CreateFxQuadraticLinkFnClass()
{
    return new FxClass("FxQuadraticLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxQuadraticLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10400
FxClass *CreateFxCubicLinkFnClass()
{
    return new FxClass("FxCubicLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxCubicLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10490
FxClass *CreateFxSqrtLinkFnClass()
{
    return new FxClass("FxSqrtLinkFn", 0, g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxSqrtLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10520
FxClass *CreateFxNegateLinkFnClass()
{
    return new FxClass("FxNegateLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxNegateLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A105B0
FxClass *CreateFxInverseLinkFnClass()
{
    return new FxClass("FxInverseLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxInverseLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10640
FxClass *CreateFxOneClampLinkFnClass()
{
    return new FxClass("FxOneClampLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxOneClampLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A106D0
FxClass *CreateFxConstantLinkFnClass()
{
    return new FxClass("FxConstantLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxConstantLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A10760
FxClass *CreateFxCorrectiveLinkFnClass()
{
    return new FxClass("FxCorrectiveLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxCorrectiveLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A107F0
FxClass *CreateFxClampedLinearLinkFnClass()
{
    return new FxClass("FxClampedLinearLinkFn", 0,
                       g_fxLinkFnClass ? g_fxLinkFnClass : (g_fxLinkFnClass = CreateFxLinkFnClass()),
                       sizeof(FxClampedLinearLinkFn), ReturnNullObject);
}

// FUNCTION: 0x00A12450
void FUN_00A12450()
{
    if (!g_fxLinkFnRegistry)
    {
        if (!g_fxLinkFnClass)
            g_fxLinkFnClass = CreateFxLinkFnClass();
        g_fxLinkFnRegistry = static_cast<FxLinkFnArray *>(FxAlloc(sizeof(FxLinkFnArray)));
        FxConstruct(g_fxLinkFnRegistry);
        g_fxLinkFnRegistry->Reserve(12);

        if (!g_fxNullLinkFnClass)
            g_fxNullLinkFnClass = CreateFxNullLinkFnClass();
        if (!g_fxLinearLinkFnClass)
            g_fxLinearLinkFnClass = CreateFxLinearLinkFnClass();
        RegisterLinkFunction(new FxLinearLinkFn());
        if (!g_fxQuadraticLinkFnClass)
            g_fxQuadraticLinkFnClass = CreateFxQuadraticLinkFnClass();
        RegisterLinkFunction(new FxQuadraticLinkFn());
        if (!g_fxCubicLinkFnClass)
            g_fxCubicLinkFnClass = CreateFxCubicLinkFnClass();
        RegisterLinkFunction(new FxCubicLinkFn());
        if (!g_fxSqrtLinkFnClass)
            g_fxSqrtLinkFnClass = CreateFxSqrtLinkFnClass();
        RegisterLinkFunction(new FxSqrtLinkFn());
        if (!g_fxNegateLinkFnClass)
            g_fxNegateLinkFnClass = CreateFxNegateLinkFnClass();
        RegisterLinkFunction(new FxNegateLinkFn());
        if (!g_fxInverseLinkFnClass)
            g_fxInverseLinkFnClass = CreateFxInverseLinkFnClass();
        RegisterLinkFunction(new FxInverseLinkFn());
        if (!g_fxOneClampLinkFnClass)
            g_fxOneClampLinkFnClass = CreateFxOneClampLinkFnClass();
        RegisterLinkFunction(new FxOneClampLinkFn());
        if (!g_fxConstantLinkFnClass)
            g_fxConstantLinkFnClass = CreateFxConstantLinkFnClass();
        RegisterLinkFunction(new FxConstantLinkFn());
        if (!g_fxCorrectiveLinkFnClass)
            g_fxCorrectiveLinkFnClass = CreateFxCorrectiveLinkFnClass();
        RegisterLinkFunction(new FxCorrectiveLinkFn());
        RegisterLinkFunction(new FxNullLinkFn("custom"));
        RegisterLinkFunction(new FxNullLinkFn("perlin noise"));
        if (!g_fxClampedLinearLinkFnClass)
            g_fxClampedLinearLinkFnClass = CreateFxClampedLinearLinkFnClass();
        RegisterLinkFunction(new FxClampedLinearLinkFn());
    }
}

// FUNCTION: 0x00A12960
void FUN_00A12960()
{
    if (g_fxLinkFnRegistry)
    {
        unsigned int num = g_fxLinkFnRegistry->count;
        for (unsigned int i = 0; i < num; ++i)
        {
            FxLinkFn *obj = g_fxLinkFnRegistry->data[i];
            if (obj)
            {
                delete obj;
            }
        }
        FxClearArray(*g_fxLinkFnRegistry);
        FxDestroy(g_fxLinkFnRegistry);
        FxFree(g_fxLinkFnRegistry, sizeof(FxLinkFnArray));
        g_fxLinkFnRegistry = 0;
    }
}

// Slots 3 to 5: the exe shares these bodies with identical code (0x00455850 the one-argument no-op, 0x004F9390 the
// address of +8, 0x0086A210 the dword at +0x1C).
void FxLinkFn::Serialize(FxArchive &)
{
}

const FxString &FxLinkFn::vf10() const
{
    return unk8;
}

unsigned int FxLinkFn::vf14()
{
    return params.Length();
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxNullLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxNullLinkFn::vf14()
{
    return extraParams.count;
}

int FxNullLinkFn::vf20()
{
    return 0;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxLinearLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxLinearLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxLinearLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxLinearLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int FxLinearLinkFn::vf20()
{
    return 1;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxQuadraticLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxQuadraticLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxQuadraticLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxQuadraticLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int FxQuadraticLinkFn::vf20()
{
    return 2;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxCubicLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxCubicLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxCubicLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxCubicLinkFn::vf1C at 0x00A11050.
float FxNullLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxCubicLinkFn::vf20()
{
    return 3;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxSqrtLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxSqrtLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxSqrtLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxSqrtLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxSqrtLinkFn::vf20()
{
    return 4;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxNegateLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxNegateLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNegateLinkFn::vf18 at 0x00A111F0.
FxString &FxNullLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxNegateLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxNegateLinkFn::vf20()
{
    return 5;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxInverseLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxInverseLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxInverseLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxInverseLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxInverseLinkFn::vf20()
{
    return 6;
}

// Folded with FxOneClampLinkFn::vf10 at 0x00A11390.
const FxString &FxClampedLinearLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxOneClampLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxOneClampLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxOneClampLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxConstantLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxConstantLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxConstantLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxConstantLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

// Folded with FxClampedLinearLinkFn::vf10 at 0x00A11390.
const FxString &FxCorrectiveLinkFn::vf10() const
{
    return description;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxCorrectiveLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxCorrectiveLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxCorrectiveLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxCorrectiveLinkFn::vf20()
{
    return 9;
}

// Folded with Stub::GetDword_0x38 at 0x00870300.
unsigned int FxClampedLinearLinkFn::vf14()
{
    return extraParams.count;
}

// Folded with FxNullLinkFn::vf18 at 0x00A111F0.
FxString &FxClampedLinearLinkFn::vf18(unsigned int index)
{
    FxName *name = &extraParams.data[index].name;
    FxString &string = name->GetAsString();
    return string;
}

// Folded with FxNullLinkFn::vf1C at 0x00A11050.
float FxClampedLinearLinkFn::vf1C(unsigned int index)
{
    return extraParams.data[index].value;
}

int FxClampedLinearLinkFn::vf20()
{
    return 10;
}

} // namespace Face
} // namespace OC3Ent
