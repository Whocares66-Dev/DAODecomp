// The original translation unit of the object 0x00A2A5F0..0x00A2AEB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/Field.h"

void __cdecl _invalid_parameter_noinfo();

struct FlatRefLocal
{
    int v[4];
};

void _invalid_parameter_noinfo();

#include <wchar.h>
#include "Gff4/TypeWord.h"
#include <algorithm>
#include <new>
#include <string.h>

namespace Gff4
{
static __forceinline void InitializeField(Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

} // namespace Gff4

static __forceinline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

namespace Gff4
{
static __forceinline int AddUniqueTemplate(ECBase::ECDynArray<Template> &templates, const Template &sorted)
{
    int idx = templates.IndexOf(sorted);
    if (idx == -1)
    {
        idx = templates.size();
        templates.push_back(sorted);
    }
    return idx;
}

} // namespace Gff4

int dao_emit_FlatFile_AddString(Gff4::FlatFile *f, void *name);

// From src/Resources/0x00A2A5F0_Gff4_FlatRef_GetFieldRef.cpp
// FUNCTION: 0x00A2A5F0
void *Gff4::FlatRef::GetFieldRef(void *out, void *field)
{
    if (field)
    {
        FieldRef *f = (FieldRef *)field;
        unsigned int off = f->offset + dataOffset;
        ((FlatRef *)out)->Set(file, f->index, off);
        return out;
    }
    *(int *)out = 0;
    return out;
}

// FUNCTION: 0x00A2A630
bool Gff4::FlatFile::FieldAlignmentGreater(const Field &a, const Field &b)
{
    unsigned int alignA = GetTypeAlignment(TypeWord(a.typeWord));
    unsigned int alignB = GetTypeAlignment(TypeWord(b.typeWord));
    return alignB < alignA;
}

// From src/Resources/0x00A2A9C0_Gff4_FlatRef_GetDataPtr.cpp
// FUNCTION: 0x00A2A9C0
void *Gff4::FlatRef::GetDataPtr()
{
    return dataOffsetPtr + (unsigned int)file->data.GetData();
}

// From src/Resources/0x00A2AA10_Gff4_FlatRef_GetFieldPtr.cpp
// FUNCTION: 0x00A2AA10
void *Gff4::FlatRef::GetFieldPtr(void *field)
{
    int off = ((Field *)field)->offset;
    return (char *)GetDataPtr() + off;
}

// From src/Resources/0x00A2AA30_Gff4_FlatRef_SetOffsetField.cpp
// FUNCTION: 0x00A2AA30
void Gff4::FlatRef::SetOffsetField(void *field, unsigned int value)
{
    if (field)
    {
        unsigned int flags = ((Field *)field)->typeWord;
        bool a = ((flags >> 0x1d) & 1) != 0;
        if (!a)
        {
            a = ((flags >> 0x1f) & 1) != 0;
            if (!a)
            {
                if ((flags & 0xffff) != 0xe)
                    return;
            }
        }
        if ((flags & 0xffff) == 0xffff)
        {
            unsigned char s = (unsigned char)((flags >> 0x1f) & 1);
            if (!s)
                return;
        }
        unsigned int *p = (unsigned int *)GetFieldPtr(field);
        *p = value;
    }
}

// From src/Resources/0x00A2AA80_Gff4_FlatRef_SetGenericRef.cpp
// FUNCTION: 0x00A2AA80
void Gff4::FlatRef::SetGenericRef(void *field, TypeWord a, unsigned int b)
{
    if (field != 0)
    {
        unsigned int flags = ((unsigned int *)field)[1];
        unsigned char hi = (unsigned char)(flags >> 29);
        if ((hi & 1) != 0)
        {
            if ((flags & 0xffff) == 0xffff)
            {
                unsigned int *p = (unsigned int *)GetFieldPtr(field);
                p[0] = a.value;
                p[1] = b;
            }
        }
    }
}

// From src/Resources/0x00A2AAC0_Gff4_FlatRef_SetStructRefField.cpp
// FUNCTION: 0x00A2AAC0
void Gff4::FlatRef::SetStructRefField(Gff4::FieldRef *field, Gff4::FlatRef *target)
{
    if (field != 0 && field->IsStructRef())
    {
        FlatFile *f = this->file;
        unsigned int base = ((unsigned int *)&f->data)[1];
        if (base == 0 || ((unsigned int *)&f->data)[2] - base == 0)
        {
            base = 0;
        }
        else
        {
            if (base > ((unsigned int *)&f->data)[2])
            {
                _invalid_parameter_noinfo();
            }
            if (!(base < ((unsigned int *)&f->data)[2]))
            {
                _invalid_parameter_noinfo();
            }
        }
        unsigned int off = (unsigned int)target->GetDataPtr() - base;
        unsigned int w = field->flags;
        if (((w << 16) >> 16) == 0xffff)
        {
            TypeWord t(target->offset | 0x40000000);
            this->SetGenericRef(field, t, off);
            return;
        }
        if (FieldRef::Bit30(w) && (unsigned int)(unsigned short)w == target->offset)
        {
            this->SetOffsetField(field, off);
        }
    }
}

// From src/Resources/0x00A2AE90_Gff4_FlatRef_GetTemplateView.cpp
// FUNCTION: 0x00A2AE90
Gff4::TemplateView *Gff4::FlatRef::GetTemplateView(void *out)
{
    file->GetTemplateView(static_cast<TemplateView *>(out), index);
    return static_cast<TemplateView *>(out);
}
