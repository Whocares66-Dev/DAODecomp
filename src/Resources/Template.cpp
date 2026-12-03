#include "Gff4/Template.h"
template <class T> struct VectorLayout
{
    void *unk0;
    T *first;
    T *last;
    T *end;
};

// FUNCTION: 0x004DBA00 ECBase::ECDynArray<Gff4::Field>::operator=
template ECBase::ECDynArray<Gff4::Field> &ECBase::ECDynArray<Gff4::Field>::operator=(
    const ECBase::ECDynArray<Gff4::Field> &);

// FUNCTION: 0x004DBDE0 ECBase::ECDynArray<Gff4::Field>::ECDynArray
template ECBase::ECDynArray<Gff4::Field>::ECDynArray(const ECBase::ECDynArray<Gff4::Field> &);

// FUNCTION: 0x004DE340 ECBase::ECDynArray<Gff4::Template>::ECDynArray
template ECBase::ECDynArray<Gff4::Template>::ECDynArray(const ECBase::ECDynArray<Gff4::Template> &);

// FUNCTION: 0x004DE3A0 ECBase::ECDynArray<Gff4::Template>::operator=
template ECBase::ECDynArray<Gff4::Template> &ECBase::ECDynArray<Gff4::Template>::operator=(
    const ECBase::ECDynArray<Gff4::Template> &);

// FUNCTION: 0x004DECD0 ECBase::ECDynArray<Gff4::Template>::ECDynArray
template ECBase::ECDynArray<Gff4::Template>::ECDynArray(unsigned int);

// FUNCTION: 0x004D5150
bool Gff4::operator==(const TemplateHeader &a, const TemplateHeader &b)
{
    return (a.structSize == b.structSize) & (a.fieldOffset == b.fieldOffset) & (a.fieldCount == b.fieldCount) &
           (a.templateId == b.templateId);
}

// FUNCTION: 0x004DA850 ECBase::ECDynArray<Gff4::Field>::operator==
template bool ECBase::ECDynArray<Gff4::Field>::operator==(const ECBase::ECDynArray<Gff4::Field> &);

// FUNCTION: 0x004DBA20 ECBase::ECDynArray<Gff4::Template>::IndexOf
template <> int ECBase::ECDynArray<Gff4::Template>::IndexOf(const Gff4::Template &value)
{
    std::vector<Gff4::Template>::iterator it = std::find(begin(), end(), value);
    if (it == end())
    {
        return -1;
    }
    return it - begin();
}

// FUNCTION: 0x004DED50 ECBase::ECDynArray<Gff4::Template>::Clear
template void ECBase::ECDynArray<Gff4::Template>::Clear(bool);

// FUNCTION: 0x008676D0 ECBase::ECDynArray<Gff4::Field>::ECDynArray
template ECBase::ECDynArray<Gff4::Field>::ECDynArray(unsigned int);

// From src/Resources/0x004860F0_Gff4_Template_AddField.cpp
// FUNCTION: 0x004860F0
void Gff4::Template::AddField(unsigned int id, FieldType typeWord)
{
    if (typeWord.lo != 0xffff || typeWord.Flag())
    {
        Field b = Field();
        b.typeWord = typeWord.value;
        b.label = id;
        fields.push_back(b);
        fieldCount = fields.size();
    }
}

// From src/Resources/0x004D9CF0_Gff4_Template_GetView.cpp
// FUNCTION: 0x004D9CF0
Gff4::View Gff4::Template::GetView() const
{
    const std::vector<FieldEntry> &v = reinterpret_cast<const std::vector<FieldEntry> &>(fields);
    return View(this, v.size() != 0 ? &*v.begin() : 0);
}

// From src/Resources/0x004DC150_Gff4_Template_AddField_int_int_int.cpp
// FUNCTION: 0x004DC150
void Gff4::Template::AddField(unsigned int id, FieldType type, int offset)
{
    Field bd = Field();
    bd.label = id;
    bd.typeWord = type.value;
    bd.offset = offset;
    fields.push_back(bd);
    fieldCount = fields.size();
}
