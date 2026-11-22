#include <string.h>
#include "Gff4/RootedFile.h"
// The schema header's vector specialization is a separate legacy layout.
namespace std {
    template<class T> class allocator;
    template<class T, class A = allocator<T> > class SchemaVector;
}
#define _VECTOR_
#define vector SchemaVector
#include "Gff4/Template.h"
#undef vector
#undef _VECTOR_

inline Gff4::Template::Template(unsigned int t)
    : unkC(unkC), fields((memset(this, 0, 16), 0))
{
    templateId = t;
}

class CCItem {
public: static void SaveSchema(Gff4::Template* out, void* file);
};

struct LocalTemplate : Gff4::Template {
    LocalTemplate(unsigned int t) : Gff4::Template(t) {}
    ~LocalTemplate() { reinterpret_cast<std::vector<void*>*>(&fields)->_Tidy(); }
};

__forceinline void AddListField(Gff4::Template* schema, Gff4::RootedFile* file, Gff4::Template* t, unsigned int id) {
    typedef void (Gff4::Template::*AddFieldFn)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddWordFn)(unsigned int, Gff4::TypeWord);
    AddFieldFn add = &Gff4::Template::AddField;
    (schema->*reinterpret_cast<AddWordFn>(add))(id, file->AddTemplate(t) | 0xc0000000);
}
class ItemLocation {
public:
    static void AddItemListToSchema(Gff4::Template* schema, Gff4::RootedFile* file, unsigned int id);
};

// FUNCTION: 0x00762610
void ItemLocation::AddItemListToSchema(Gff4::Template* schema, Gff4::RootedFile* file, unsigned int id)
{
    LocalTemplate t(0x314c5449);
    CCItem::SaveSchema(&t, file);
    AddListField(schema, file, &t, id);
}
