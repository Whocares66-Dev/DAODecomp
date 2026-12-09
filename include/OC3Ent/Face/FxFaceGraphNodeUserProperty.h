#pragma once
// OC3Ent::Face::FxFaceGraphNodeUserProperty: 0x20 bytes. Base FxNamedObject
// (RTTI hierarchy: FxNamedObject, FxObject, FxUseAllocator). Size: the scalar
// deleting destructor 0x00A13BB0 frees 0x20 (push 0x20; FxFree), and
// FxFaceGraphNode's +0x38 array destroys 0x20-byte elements through slot 2.
// Slots (vftable 0x00B57890): 0 0x00A13D70, 1 0x00A13D90, 2 0x00A13BB0 (scalar
// deleting destructor), 3 0x00A13C10. Members from the copy constructor
// 0x00A13980: +8 and +0xC dwords, +0x10 a float, +0x14 an array of 12-byte
// records (stride 12, each freed as (data, capacity), i.e. byte arrays:
// FxString), the array copy at 0x00A133E0.
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxPlatform.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{
class FxFaceGraphNodeUserProperty : public FxNamedObject
{
  public:
    static FxClass *ConstructClassDesc();          // 0x00A13CE0
    void SetIntegerProperty(unsigned int value);   // 0x00A132F0
    void SetStringProperty(const FxString &value); // 0x00A13350
    inline float GetFloatProperty() const
    {
        return propertyType == 2 ? realProperty : FxInvalidValue;
    }
    FxFaceGraphNodeUserProperty &operator=(const FxFaceGraphNodeUserProperty &other); // 0x00A13BD0
    explicit FxFaceGraphNodeUserProperty(int type);                                   // 0x00A13B00
    virtual void Serialize(FxArchive &arc);                                           // 0x00A13C10
    virtual FxClass *vf00();                                                          // 0x00A13D70
    virtual void vf04();                                                              // 0x00A13D90
    FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty &);                 // 0x00A13980
    virtual ~FxFaceGraphNodeUserProperty();                                           // 0x00A13A00 (body), deleting
                                                                                      // 0x00A13BB0

    unsigned int propertyType;    // +0x8 copied as a dword
    unsigned int integerProperty; // +0xC copied as a dword
    float realProperty;           // +0x10 copied through the x87 stack: a float
    FxArray<FxString> strings;    // +0x14 (data, capacity, count); 12-byte elements
};

template <> struct FxArrayStorage<FxFaceGraphNodeUserProperty> : public FxArrayFields<FxFaceGraphNodeUserProperty>
{
    __forceinline FxArrayStorage()
    {
    }

    explicit __forceinline FxArrayStorage(unsigned length)
    {
        if (!length)
            data = 0;
        else
            data = static_cast<FxFaceGraphNodeUserProperty *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }

    explicit __forceinline FxArrayStorage(const FxArrayFields<FxFaceGraphNodeUserProperty> *source)
    {
        unsigned length = source->count;
        FxFaceGraphNodeUserProperty *buffer;
        if (length == 0)
            buffer = 0;
        else
            buffer = static_cast<FxFaceGraphNodeUserProperty *>(FxAlloc(length * sizeof(*data)));
        data = buffer;
        capacity = length;
        count = 0;
    }

    ~FxArrayStorage();
};

// Out of line in its users (folded with FxArray<FxFaceGraphNodeUserProperty>::Clear at 0x00A140E0).
inline __declspec(noinline) FxArrayStorage<FxFaceGraphNodeUserProperty>::~FxArrayStorage()
{
    FxFaceGraphNodeUserProperty *end = data + count;
    for (FxFaceGraphNodeUserProperty *property = data; property != end; ++property)
    {
        if (property)
            property->~FxFaceGraphNodeUserProperty();
    }
    FxFree(data, capacity * sizeof(FxFaceGraphNodeUserProperty));
    data = 0;
    count = 0;
    capacity = 0;
}

template <>
__forceinline FxArray<FxFaceGraphNodeUserProperty>::FxArray(unsigned length)
    : FxArrayStorage<FxFaceGraphNodeUserProperty>(length)
{
}

// The storage destructor does the work.
template <> inline FxArray<FxFaceGraphNodeUserProperty>::~FxArray()
{
}

} // namespace Face
} // namespace OC3Ent
