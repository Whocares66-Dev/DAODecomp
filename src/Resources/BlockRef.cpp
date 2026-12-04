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

// From src/Resources/BlockRef.cpp
// FUNCTION: 0x004782F0
void Gff4::BlockRef::SetListUInt8(unsigned int index, unsigned char *value)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->WriteByte(size * index + 4, value);
    }
}

// From src/Resources/0x00478340_Gff4_BlockRef_SetUInt8.cpp
// FUNCTION: 0x00478340
void Gff4::BlockRef::SetUInt8(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = (Gff4::Field *)view.FindFieldById(fieldId);
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 0)
            return;
        block->WriteByte(GetFieldOffset(field) + blockOffset, (unsigned char *)value);
    }
}

// From src/Resources/0x004783B0_Gff4_BlockRef_SetInt32.cpp
// FUNCTION: 0x004783B0
inline __declspec(noinline) void Gff4::BlockRef::SetInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int w = field->typeWord;
        bool neg = ((w >> 0x1f) & 1) != 0;
        bool b29 = ((w >> 0x1d) & 1) != 0;
        bool b30 = ((w >> 0x1e) & 1) != 0;
        if (!neg && !b29 && !b30 && (w & 0xffff) == 5)
        {
            block->WriteUint32(GetFieldOffset(field) + blockOffset, (unsigned int *)value);
        }
    }
}

// From src/Resources/0x00478420_Gff4_BlockRef_SetUInt32.cpp
// FUNCTION: 0x00478420
inline __declspec(noinline) void Gff4::BlockRef::SetUInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        unsigned char a = (unsigned char)(flags >> 31) & 1;
        if (a)
            return;
        unsigned char b = (unsigned char)(flags >> 29) & 1;
        if (b)
            return;
        unsigned char c = (unsigned char)(flags >> 30) & 1;
        if (c)
            return;
        if ((flags & 0xffff) == 4)
        {
            block->WriteUint32(GetFieldOffset(field) + blockOffset, (unsigned int *)value);
        }
    }
}

// FUNCTION: 0x004799E0
inline __declspec(noinline) void Gff4::BlockRef::SetStringById(unsigned int id, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
    if (field != 0)
    {
        unsigned int tw = field->typeWord;
        bool neg = ((tw >> 31) & 1) != 0;
        if (!neg)
        {
            bool f29 = ((tw >> 29) & 1) != 0;
            if (!f29)
            {
                bool f30 = ((tw >> 30) & 1) != 0;
                if (!f30)
                {
                    if ((tw & 0xffff) == 0xe)
                    {
                        block->SetString(GetFieldOffset(field) + blockOffset, static_cast<std::wstring *>(value));
                    }
                }
            }
        }
    }
}

void dao_emit_BlockRef_comdats(Gff4::BlockRef *r, unsigned int id, void *v)
{
    r->SetInt32(id, v);
    r->SetUInt32(id, v);
    r->SetStringById(id, v);
}

// From src/Resources/0x0047C8E0_Gff4_BlockRef_GetRawDword.cpp
// FUNCTION: 0x0047C8E0
unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, unsigned int *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return block->ReadUint32Checked(blockOffset + GetFieldOffset(field),
                                        reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return *defaultValue;
}

// From src/Resources/0x0047C940_Gff4_BlockRef_GetListElementByte.cpp
// FUNCTION: 0x0047C940
unsigned char Gff4::BlockRef::GetListElementByte(int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadByteChecked(size * index + 4, TypeWord(offset));
    }
    return 0;
}

// From src/Resources/0x004D9F30_Gff4_BlockRef_GetStructLabel.cpp
// FUNCTION: 0x004D9F30
unsigned int Gff4::BlockRef::GetStructLabel()
{
    Gff4::TemplateView buf;
    Gff4::File *f = block->file;
    Gff4::TemplateView *v = f->GetTemplateViewRef(&buf, offset);
    return v->GetLabel();
}

// From src/Resources/0x004D9F60_Gff4_BlockRef_GetField.cpp
// FUNCTION: 0x004D9F60
void *Gff4::BlockRef::GetField(unsigned int id)
{
    Gff4::TemplateView buf;
    return Find(this, &buf, id);
}

// From src/Resources/0x004D9F90_Gff4_BlockRef_HasField.cpp
// FUNCTION: 0x004D9F90
bool Gff4::BlockRef::HasField(unsigned int id)
{
    Gff4::TemplateView buf;
    Gff4::File *f = block->file;
    return f->GetTemplateViewRef(&buf, offset)->FindFieldById(id) != 0;
}

// FUNCTION: 0x004D9FC0
Gff4::BlockRef Gff4::BlockRef::GetStructField(unsigned int fieldId)
{
    TemplateView view;
    Field *field = Find(this, &view, fieldId);
    if (field)
    {
        fieldId = field->typeWord;
        unsigned char isStruct = (unsigned char)(fieldId >> 30);
        if (isStruct & 1)
        {
            unsigned int fieldOffset = GetFieldOffset(field);
            fieldId &= 0xbfffffff;
            return BlockRef(block, fieldOffset + blockOffset, TypeWord(fieldId));
        }
    }
    return BlockRef(0, 0, TypeWord(0));
}

// From src/Resources/0x004DA040_Gff4_BlockRef_GetStructListField.cpp
// FUNCTION: 0x004DA040
Gff4::BlockRef *Gff4::BlockRef::GetStructListField(BlockRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field =
        (Gff4::Field *)((Gff4::TemplateView *)file->GetTemplateViewRef(&view, offset))->FindFieldById(id);
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        bool hi = ((flags >> 31) & 1) != 0;
        bool mid = ((flags >> 30) & 1) != 0;
        if (hi && mid)
        {
            ((BlockRef *)out)
                ->BlockRef::BlockRef(block, GetFieldOffset(field) + blockOffset,
                                     TypeWord(field->typeWord & 0x7fffffff));
            return out;
        }
    }
    Gff4::BlockRef *o = (Gff4::BlockRef *)out;
    o->block = 0;
    o->blockOffset = 0;
    o->offset = 0;
    return out;
}

// From src/Resources/0x004DA0C0_Gff4_BlockRef_GetGenericRefField.cpp
// FUNCTION: 0x004DA0C0
Gff4::RefOut Gff4::BlockRef::GetGenericRefField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field =
        (Gff4::Field *)((Gff4::TemplateView *)file->GetTemplateViewRef(&view, offset))->FindFieldById(fieldId);
    if (field != 0)
    {
        unsigned char hi = (unsigned char)(field->typeWord >> 29);
        if ((hi & 1) != 0 && (field->typeWord & 0xffff) == 0xffff)
        {
            return Gff4::RefOut(GetFieldOffset(field) + blockOffset, block);
        }
    }
    return Gff4::RefOut();
}

// From src/Resources/0x004DA130_Gff4_BlockRef_GetGenericListField.cpp
// FUNCTION: 0x004DA130
Gff4::BlockRef *Gff4::BlockRef::GetGenericListField(BlockRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field = static_cast<Gff4::Field *>(file->GetTemplateViewRef(&view, offset)->FindFieldById(id));
    if (field)
    {
        unsigned int fieldOffset = GetFieldOffset(field);
        unsigned int flags = field->typeWord;
        if (((unsigned char)(flags >> 31) & 1) && ((unsigned char)(flags >> 29) & 1) && (flags & 0xffff) == 0xffff)
        {
            out->BlockRef::BlockRef(block, GetFieldOffset(field) + blockOffset, TypeWord(field->typeWord & 0x7fffffff));
            return out;
        }
    }
    out->block = 0;
    out->blockOffset = 0;
    out->offset = 0;
    return out;
}

// From src/Resources/0x004DA1C0_Gff4_BlockRef_GetGenericListElement.cpp
// FUNCTION: 0x004DA1C0
void *Gff4::BlockRef::GetGenericListElement(void *out, unsigned int index)
{
    Gff4::Block *found = 0;
    bool ok = block->FindChild(blockOffset, &found);
    unsigned int *dst = (unsigned int *)out;
    if (ok)
    {
        dst[0] = (unsigned int)found;
        dst[1] = index * 8 + 4;
        return out;
    }
    dst[0] = 0;
    return out;
}

// From src/Resources/0x004DB240_Gff4_BlockRef_IsFieldUnset.cpp
// FUNCTION: 0x004DB240
bool Gff4::BlockRef::IsFieldUnset(unsigned int id)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(id);
    if (field != 0)
    {
        return block->IsUnset(AddOffset(static_cast<volatile unsigned int &>(blockOffset),
                                        GetFieldOffset(static_cast<volatile Gff4::Field *>(field))),
                              TypeWord(field->typeWord));
    }
    return true;
}

static __forceinline Gff4::TypeWord SelectListCountType(Gff4::Block *&selected, Gff4::Block *child)
{
    selected = child;
    return Gff4::TypeWord(4);
}

// FUNCTION: 0x004DB2A0
unsigned int Gff4::BlockRef::GetListCount()
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        Block *selected = child;
        return selected->ReadUint32Checked(0, SelectListCountType(selected, child));
    }
    return 0;
}

// FUNCTION: 0x004DB2E0
void *Gff4::BlockRef::GetStructListElement(void *out, unsigned int index)
{
    Block *volatile child = 0;
    if (block->FindChild(blockOffset, (Block **)&child))
    {
        int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        SetStructListRef(static_cast<BlockRef *>(out), child, size * index + 4, offset & 0xbfffffff);
        return out;
    }
    Gff4::BlockRef *o = (Gff4::BlockRef *)out;
    o->block = 0;
    o->blockOffset = 0;
    o->offset = 0;
    return out;
}

// FUNCTION: 0x004DB360
unsigned int *Gff4::BlockRef::ReadDword(unsigned int *out)
{
    unsigned int v = block->ReadUint32Checked(blockOffset, TypeWord(4));
    *out = v;
    return out;
}

// FUNCTION: 0x004DD730
void Gff4::BlockRef::ResizeList(unsigned int count)
{
    unsigned int listCount = GetListCount();
    unsigned int n = count;
    if (n == 0)
    {
        block->RemoveChild(blockOffset);
        return;
    }
    if (n != listCount)
    {
        Gff4::Block *child = 0;
        if (block->FindChild(blockOffset, &child))
        {
            TypeWord type(offset | 0x80000000);
            unsigned int outSize, outPadded, outAlign;
            PrepareListLayout(block, outSize, outPadded, outAlign)
                ->GetTypeLayoutFwd(type, n, 0, &outSize, &outPadded, &outAlign);
            Gff4::Block *target = *(Block *volatile *)&child;
            target->WriteUint32(0, &count);
            target->ResizeData(outSize, outPadded, outAlign);
        }
        else
        {
            TypeWord type(offset | 0x80000000);
            Block *created = block->file->NewBlockFwd(type, n, 0);
            block->SetChild(blockOffset, created);
        }
    }
}

// From src/Resources/0x004DD910_Gff4_BlockRef_AppendStructListElement.cpp
// FUNCTION: 0x004DD910
void *Gff4::BlockRef::AppendStructListElement(void *outRef)
{
    unsigned int n = GetListCount();
    n = n + 1;
    ResizeList(n);
    GetStructListElement(outRef, n);
    return outRef;
}

// From src/Resources/0x004DD940_Gff4_BlockRef_NewStructBlock.cpp
// FUNCTION: 0x004DD940
void Gff4::BlockRef::NewStructBlock(unsigned int structType)
{
    unsigned int typeWord = structType | 0x40000000;
    void *pvVar1 = block->file->NewBlockFwd(TypeWord(typeWord), 0, 0);
    block->SetChild(blockOffset + 4, pvVar1);
    structType = typeWord;
    block->WriteUint32(blockOffset, &structType);
}

// From src/Resources/0x005FE630_Gff4_BlockRef_SetVector3.cpp
// FUNCTION: 0x005FE630
void Gff4::BlockRef::SetVector3(unsigned int label, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(label));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 10)
            return;
        block->WriteVector4AlignedAt(GetFieldOffset(field) + blockOffset, (__m128 *)value);
    }
}

// From src/Resources/0x005FF7A0_Gff4_BlockRef_ReadVector3ById.cpp
// FUNCTION: 0x005FF7A0
void *Gff4::BlockRef::ReadVector3ById(void *out, unsigned int label, void *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(label));
    if (field != 0)
    {
        block->ReadVector3Checked(out, blockOffset + GetFieldOffset(field),
                                  reinterpret_cast<const TypeWord &>(field->typeWord));
        return out;
    }
    float *o = (float *)out;
    float *d = (float *)defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    return out;
}

// From src/Resources/0x0062A090_Gff4_BlockRef_SetInt8.cpp
// FUNCTION: 0x0062A090
void Gff4::BlockRef::SetInt8(unsigned int fieldId, char *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) == 1)
        {
            block->WriteByte(GetFieldOffset(field) + blockOffset, (unsigned char *)value);
        }
    }
}

// From src/Resources/0x0062A260_Gff4_BlockRef_GetWideStringPointer.cpp
// FUNCTION: 0x0062A260
const wchar_t *Gff4::BlockRef::GetWideStringPointer(unsigned int fieldId, const wchar_t *const &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return static_cast<const wchar_t *>(block->GetBlockDataChecked(
            blockOffset + GetFieldOffset(field), reinterpret_cast<const TypeWord &>(field->typeWord)));
    }
    return defaultValue;
}

// From src/Resources/0x0062AB60_Gff4_BlockRef_GetUInt8.cpp
// FUNCTION: 0x0062AB60
unsigned char Gff4::BlockRef::GetUInt8(unsigned int fieldId, unsigned char *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return block->ReadByteChecked(blockOffset + GetFieldOffset(field),
                                      reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return *defaultValue;
}

// From src/Resources/0x0062F610_Gff4_BlockRef_SetFloat.cpp
// FUNCTION: 0x0062F610
void Gff4::BlockRef::SetFloat(unsigned int fieldId, float *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 8)
            return;
        Gff4::Field *f = (Gff4::Field *)block;
        f->StoreFloat(GetFieldOffset(field) + blockOffset, value);
    }
}

// From src/Resources/0x00630810_Gff4_BlockRef_SetTlkString.cpp
// FUNCTION: 0x00630810
void Gff4::BlockRef::SetTlkString(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (!neg)
        {
            bool f29 = ((t >> 29) & 1) != 0;
            if (!f29)
            {
                bool f30 = ((t >> 30) & 1) != 0;
                if (!f30 && (t & 0xffff) == 0x11)
                {
                    block->SetLocalisedString(GetFieldOffset(field) + blockOffset, value);
                }
            }
        }
    }
}

// From src/Resources/0x006315C0_Gff4_BlockRef_GetFloat.cpp
// FUNCTION: 0x006315C0
float Gff4::BlockRef::GetFloat(unsigned int fieldId, const float &defaultValue)
{
    TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Field *field = static_cast<Field *>(view.FindFieldById(fieldId));
    if (field)
    {
        return block->ReadFloatAt(blockOffset + GetFieldOffset(field),
                                  reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return defaultValue;
}

// From src/Resources/0x00642D10_Gff4_BlockRef_ResolveStruct.cpp
// FUNCTION: 0x00642D10
Gff4::Handle *Gff4::BlockRef::ResolveStruct(Gff4::Handle *out)
{
    unsigned int tmp;
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset + 4, &child))
    {
        unsigned int *p = ReadDword(&tmp);
        unsigned char w = (unsigned char)(*p >> 30);
        if (w & 1)
        {
            unsigned int *q = ReadDword(&tmp);
            *q &= 0xbfffffff;
            unsigned int word = *q;
            out->blockOffset = 0;
            out->block = child;
            out->typeWord.value = word;
            return out;
        }
    }
    out->block = 0;
    out->typeWord = 0;
    out->blockOffset = 0;
    return out;
}

// From src/Resources/0x00642D90_Gff4_BlockRef_AllocateReferenced.cpp
// FUNCTION: 0x00642D90
void Gff4::BlockRef::AllocateReferenced()
{
    void *p = block->file->NewBlockFwd(TypeWord(offset), 0, 0);
    block->SetChild(blockOffset, p);
}

// From src/Resources/0x00642DC0_Gff4_BlockRef_IsReferenceNull.cpp
// FUNCTION: 0x00642DC0
bool Gff4::BlockRef::IsReferenceNull()
{
    Gff4::Block *local = 0;
    bool r = block->FindChild(blockOffset, &local);
    return !r;
}

// From src/Resources/0x00642E10_Gff4_BlockRef_GetTypeWord.cpp
// FUNCTION: 0x00642E10
int *Gff4::BlockRef::GetTypeWord(int *out)
{
    *out = offset;
    return out;
}

// FUNCTION: 0x00643220
Gff4::Handle Gff4::BlockRef::ResolveReference()
{
    Gff4::Block *child = 0;
    Gff4::Handle r;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned char bit;
        {
            int type;
            bit = static_cast<unsigned char>(static_cast<unsigned int>(*GetTypeWord(&type)) >> 30);
        }
        if (bit & 1)
        {
            int type;
            unsigned int *tw = reinterpret_cast<unsigned int *>(GetTypeWord(&type));
            *tw = *tw & 0xbfffffff;
            unsigned int v = *tw;
            r.blockOffset = 0;
            r.block = child;
            r.typeWord = v;
            return r;
        }
    }
    r.block = 0;
    r.typeWord = 0;
    r.blockOffset = 0;
    return r;
}

// FUNCTION: 0x006432A0
void Gff4::BlockRef::SetWideString(int fieldId, void *text)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) == 0xe)
        {
            block->SetStringPtr(GetFieldOffset(field) + blockOffset, static_cast<wchar_t **>(text));
        }
    }
}

// From src/Resources/0x00643390_Gff4_BlockRef_SetUInt64.cpp
// FUNCTION: 0x00643390
void Gff4::BlockRef::SetUInt64(unsigned int fieldId, unsigned long long *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 6)
            return;
        block->WriteUInt64(GetFieldOffset(field) + blockOffset, value);
    }
}

// From src/Resources/0x00643ED0_Gff4_BlockRef_GetUInt64.cpp
// FUNCTION: 0x00643ED0
unsigned long long Gff4::BlockRef::GetUInt64(int fieldId, unsigned long long *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *f = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (f != 0)
    {
        unsigned int t = f->typeWord;
        return block->ReadUInt64Checked(
            AddOffset(*(volatile int *)&blockOffset, GetFieldOffset(static_cast<volatile Gff4::Field *>(f))),
            TypeWord(t));
    }
    return *defaultValue;
}

// From src/Resources/0x0067BAD0_Gff4_BlockRef_SetListElementDword.cpp
// FUNCTION: 0x0067BAD0
void Gff4::BlockRef::SetListElementDword(int index, int *value)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(Gff4::TypeWord(offset));
        child->WriteUint32(size * index + 4, (unsigned int *)value);
    }
}

// From src/Resources/0x0067D330_Gff4_BlockRef_GetListElementDword.cpp
// FUNCTION: 0x0067D330
unsigned int Gff4::BlockRef::GetListElementDword(int n)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadUint32Checked(size * n + 4, TypeWord(offset));
    }
    return 0;
}

// From src/Resources/0x006968E0_Gff4_BlockRef_SetQuaternion.cpp
// FUNCTION: 0x006968E0
void Gff4::BlockRef::SetQuaternion(unsigned int label, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(label));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 0xd)
            return;
        block->WriteVector4At(GetFieldOffset(field) + blockOffset, (float *)value);
    }
}

// FUNCTION: 0x00697C10
Quaternion Gff4::BlockRef::GetQuaternion(unsigned int fieldId, const Quaternion &defaultValue)
{
    TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Field *field = view.FindFieldById(fieldId);
    if (field != 0)
        return block->ReadQuaternionChecked(blockOffset + GetFieldOffset(field), TypeWord(field->typeWord));
    return defaultValue;
}

// FUNCTION: 0x0069BE50
void Gff4::BlockRef::SetListElementString(int index, void *str)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->SetString(size * index + 4, static_cast<std::wstring *>(str));
    }
}

// FUNCTION: 0x0069F9F0
void Gff4::BlockRef::SetReferenceNull()
{
    block->RemoveChild(blockOffset);
}

// From src/Resources/0x006A4860_Gff4_BlockRef_SetSint16.cpp
// FUNCTION: 0x006A4860
void Gff4::BlockRef::SetSint16(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = (Gff4::Field *)view.FindFieldById(fieldId);
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 3)
            return;
        block->WriteUInt16(GetFieldOffset(field) + blockOffset, (unsigned short *)value);
    }
}

// From src/Resources/0x006AD530_Gff4_BlockRef_GetUInt16.cpp
// FUNCTION: 0x006AD530
unsigned short Gff4::BlockRef::GetUInt16(int fieldId, short *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return block->ReadUInt16Checked(blockOffset + GetFieldOffset(field),
                                        reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return *defaultValue;
}

// From src/Resources/0x006EB250_Gff4_BlockRef_SetUInt16.cpp
// FUNCTION: 0x006EB250
void Gff4::BlockRef::SetUInt16(unsigned int label, unsigned short *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(label));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 2)
            return;
        block->WriteUInt16(GetFieldOffset(field) + blockOffset, value);
    }
}

// From src/Resources/0x0079A770_Gff4_BlockRef_GetListElementVector3.cpp
// FUNCTION: 0x0079A770
void *Gff4::BlockRef::GetListElementVector3(float *out, unsigned int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->ReadVector3Checked(out, size * index + 4, TypeWord(offset));
        return out;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    return out;
}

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

// From src/Resources/0x00479960_Gff4_BlockRef_GetStringById.cpp
// FUNCTION: 0x00479960
ECBase::ECString Gff4::BlockRef::GetStringById(unsigned int id, const ECBase::ECString &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
    if (field != 0)
        return block->ReadStringChecked(blockOffset + GetFieldOffset(field), TypeWord(field->typeWord));
    return defaultValue;
}

// From src/Resources/0x00630880_Gff4_BlockRef_GetTlkString.cpp
// FUNCTION: 0x00630880
LocString Gff4::BlockRef::GetTlkString(unsigned int id, const LocString &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
    if (field != 0)
    {
        return block->ReadTlkStringAt(blockOffset + GetFieldOffset(field), TypeWord(field->typeWord));
    }
    return defaultValue;
}

// From src/Resources/0x0069BDE0_Gff4_BlockRef_GetListElementString.cpp
// FUNCTION: 0x0069BDE0
ECBase::ECString Gff4::BlockRef::GetListElementString(int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = GetElementSize(offset, &block);
        index = index * size + 4;
        return child->ReadStringChecked(index, TypeWord(offset));
    }
    return ECBase::ECString();
}

// FUNCTION: 0x00643310
Gff4::Handle Gff4::BlockRef::GetReferenceField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field)
    {
        Gff4::TypeWord tw = field->typeWord;
        unsigned char ref = (unsigned char)((tw.value >> 29) & 1);
        if (ref)
        {
            tw.value &= 0xdfffffff;
            return Gff4::Handle(block, GetFieldOffset(field) + blockOffset, tw);
        }
    }
    return Gff4::Handle(0);
}

// FUNCTION: 0x0069FB10 std::vector<TintBlock>::size
template std::vector<TintBlock>::size_type std::vector<TintBlock>::size() const;

// folded in the exe with Stub::SetDword_0x8 (0x0041CD70)
__declspec(noinline) void Gff4::FileHeader::SetPlatform(int value)
{
    platform = value;
}
