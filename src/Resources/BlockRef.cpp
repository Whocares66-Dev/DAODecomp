#include "PCH/ResourcesPCH.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "LocString.h"

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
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
