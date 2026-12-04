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

void dao_emit_BlockRef_comdats(Gff4::BlockRef *r, unsigned int id, void *v)
{
    r->SetInt32(id, v);
    r->SetUInt32(id, v);
    r->SetStringById(id, v);
}

static __forceinline Gff4::TypeWord SelectListCountType(Gff4::Block *&selected, Gff4::Block *child)
{
    selected = child;
    return Gff4::TypeWord(4);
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

// FUNCTION: 0x0069FB10 std::vector<TintBlock>::size
template std::vector<TintBlock>::size_type std::vector<TintBlock>::size() const;
