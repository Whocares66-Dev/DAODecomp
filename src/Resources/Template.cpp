#include "Gff4/Template.h"
template <class T> struct VectorLayout
{
    void *unk0;
    T *first;
    T *last;
    T *end;
};

// LTCG: 0x004860C0 is the out-of-line COMDAT copy of
// Gff4::Template::Template(unsigned int), which Gff4/Template.h defines inline
// (its callers, e.g. AIMaster::DefineSaveStruct 0x0064B4D0, inline it). No file
// defines it out of line, so it is set aside for the whole-program build
// (dev/2026-11-24-wave-W1.md).
// FUNCTION: 0x004860C0

// From src/Resources/0x004860F0_Gff4_Template_AddField.cpp
// FUNCTION: 0x004860F0
void Gff4::Template::AddField(unsigned int id, FieldType typeWord)
{
    if (typeWord.lo != 0xffff || typeWord.Flag())
    {
        Field b = Field();
        b.typeWord = typeWord.value;
        b.unk0 = id;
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
    bd.unk0 = id;
    bd.typeWord = type.value;
    bd.unk08 = offset;
    fields.push_back(bd);
    fieldCount = fields.size();
}
