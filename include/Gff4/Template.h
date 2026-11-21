#pragma once
#include <vector>
namespace std { template<> class vector<void*, allocator<void*> > { public: vector(unsigned int); void* unk0; void** first; void** last; void** end; }; }
namespace Gff4 {
struct Z { int v; Z() : v(0) {} };
struct FieldType {
    union { unsigned int value; struct { unsigned int lo : 16; unsigned int rest : 16; }; };
    bool Flag() const { return ((value >> 0x1d) & 1) != 0; }
};
struct Binding { unsigned int id; FieldType type; unsigned int zero; };
struct FieldEntry { int a; int b; int c; };
class Template;
struct View {
    int z0; int z1; const Template* owner; const FieldEntry* field;
    View(const Template* o, const FieldEntry* f) : owner(o), field(f) { z0 = 0; z1 = 0; }
};
class Template {
public:
    Template(unsigned int id);
    void AddField(unsigned int id, FieldType typeWord);
    View GetView() const;
    void AddField(int a, int b, int c);
    unsigned int templateId;
    int fieldCount;
    int unk8;
    Z unkC;
    std::vector<void*> fields;
};
}
namespace Input { struct Binding { int a; int b; int c; }; }


