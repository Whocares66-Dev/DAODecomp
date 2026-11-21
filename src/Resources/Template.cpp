#include "../../include/Gff4/Template.h"
template<class T> struct VectorLayout { void* unk0; T* first; T* last; T* end; };

// From src/Resources/0x004860C0_Gff4_Template_Template.cpp
// FUNCTION: 0x004860C0
Gff4::Template::Template(unsigned int id)
    : templateId(0), fieldCount(0), unk8(0), fields(0)
{
    templateId = id;
}

// From src/Resources/0x004860F0_Gff4_Template_AddField.cpp
// FUNCTION: 0x004860F0
void Gff4::Template::AddField(unsigned int id, FieldType typeWord)
{
    if (typeWord.lo != 0xffff || typeWord.Flag()) {
        Binding b = Binding();
        b.type = typeWord;
        b.id = id;
        std::vector<Binding>* v = reinterpret_cast<std::vector<Binding>*>(&fields);
        v->push_back(b);
        Binding* p = reinterpret_cast<VectorLayout<Binding>*>(v)->first;
        if (p == 0) {
            fieldCount = 0;
            return;
        }
        fieldCount = ((int)reinterpret_cast<VectorLayout<Binding>*>(v)->last - (int)p) / 12;
    }
}

// From src/Resources/0x004D9CF0_Gff4_Template_GetView.cpp
// FUNCTION: 0x004D9CF0
Gff4::View Gff4::Template::GetView() const
{
    const std::vector<FieldEntry>& v = reinterpret_cast<const std::vector<FieldEntry>&>(fields);
    return View(this, v.size() != 0 ? &*v.begin() : 0);
}

// From src/Resources/0x004DC150_Gff4_Template_AddField_int_int_int.cpp
// FUNCTION: 0x004DC150
void Gff4::Template::AddField(int a, int b, int c)
{
    Input::Binding bd = Input::Binding();
    bd.a = a;
    bd.b = b;
    bd.c = c;
    std::vector<Input::Binding>* v = reinterpret_cast<std::vector<Input::Binding>*>(&fields);
    v->push_back(bd);
    Input::Binding* p = reinterpret_cast<VectorLayout<Input::Binding>*>(v)->first;
    fieldCount = (p == 0) ? 0 : ((int)reinterpret_cast<VectorLayout<Input::Binding>*>(v)->last - (int)p) / 12;
}


