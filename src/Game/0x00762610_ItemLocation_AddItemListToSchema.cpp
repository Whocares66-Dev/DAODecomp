#include <string.h>
namespace std {
template<class T> struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    void* unk0C;
};
}

namespace Gff4 { struct Template; }
class CCItem {
public: static void SaveSchema(Gff4::Template* out, void* file);
};

namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord(unsigned int v) : value(v) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};
struct Template {
    unsigned int tag;
    int unk04;
    int unk08;
    int unk0c;
    std::vector<void*> fields;

    Template(unsigned int t)
        : fields((memset(this, 0, 16), 0))
    {
        tag = t;
    }
    void AddField(unsigned int id, TypeWord typeWord);
};
struct RootedFile {
    int AddTemplate(void* templateByValue);
};
}

__forceinline void AddListField(Gff4::Template* schema, Gff4::RootedFile* file, Gff4::Template* t, unsigned int id) {
    schema->AddField(id, file->AddTemplate(t) | 0xc0000000);
}
class ItemLocation {
public:
    static void AddItemListToSchema(Gff4::Template* schema, Gff4::RootedFile* file, unsigned int id);
};

// FUNCTION: 0x00762610
void ItemLocation::AddItemListToSchema(Gff4::Template* schema, Gff4::RootedFile* file, unsigned int id)
{
    Gff4::Template t(0x314c5449);
    CCItem::SaveSchema(&t, file);
    AddListField(schema, file, &t, id);
}



