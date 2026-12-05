// The original translation unit of the object 0x0069F990..0x0069FC90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "StringHandlePair.h"
#include "TintBlock.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "Quaternion.h"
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

#include "ItemRepository.h"
#include "ItemLocation.h"
#include "ListItemLocation.h"
#include "dao_vc8_intrin.h"
#include "DirtyFlaggable.h"
#include "ECBase/ECDynArray.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include <vector>
#include "DirtyFlaggableInline.h"

template <> void ECBase::ECDynArray<void *>::RemoveValue(void *const &value) throw();

inline DirtyFlaggable::~DirtyFlaggable()
{
    void *p = this;
    s_registry.RemoveValue(p);
}

// From src/Core/0x0069F780_StringHandlePair_StringHandlePair.cpp
// FUNCTION: 0x0069F780
StringHandlePair::~StringHandlePair()
{
    res.Release();
}

// From
// src/Core/0x0069F990_StringHandlePair_StringHandlePair_conststd_wstring_constvoid.cpp
// FUNCTION: 0x0069F990
StringHandlePair::StringHandlePair(const ECBase::ECString &name, const void *handle)
    : text(name), res(*(const Resources *)handle)
{
}

// FUNCTION: 0x0069F9F0
void Gff4::BlockRef::SetReferenceNull()
{
    block->RemoveChild(blockOffset);
}

// From src/Game/0x0069FA00_ItemRepository_CountItemsIf.cpp
// FUNCTION: 0x0069FA00
int ItemRepository::CountItemsIf(unsigned char (*predicate)(CCItem *))
{
    int count = 0;
    ItemIteratorHandle handle(this);

    while (handle.handle ? static_cast<ItemIteratorImpl *>(handle.handle)->IsValidBool() : false)
    {
        if (!handle.handle)
            break;
        CCItem *item = static_cast<CCItem *>(static_cast<ItemIteratorImpl *>(handle.handle)->Current());
        if (item && predicate(item))
            ++count;
        if (!handle.handle)
            break;
        static_cast<ItemIteratorImpl *>(handle.handle)->Next();
    }
    return count;
}

// From
// src/Core/0x0069FAB0_StringHandlePair_StringHandlePair_constStringHandlePair.cpp
// FUNCTION: 0x0069FAB0
StringHandlePair::StringHandlePair(const StringHandlePair &source) : text(source.text), res(source.res)
{
}
