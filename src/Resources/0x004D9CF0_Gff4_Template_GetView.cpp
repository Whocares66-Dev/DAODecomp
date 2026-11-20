#include <vector>

namespace Gff4 {
struct FieldEntry { int a; int b; int c; };
class Template;
struct View {
    int z0;
    int z1;
    const Template* owner;
    const FieldEntry* field;
    View(const Template* o, const FieldEntry* f) : owner(o), field(f) { z0 = 0; z1 = 0; }
};
class Template {
public:
    unsigned int templateId;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<FieldEntry> fields;
    View GetView() const;
};
}

// FUNCTION: 0x004D9CF0
Gff4::View Gff4::Template::GetView() const
{
    const std::vector<FieldEntry>& v = fields;
    return View(this, v.size() != 0 ? &*v.begin() : 0);
}
