namespace std {
template<class T> struct vector {
    vector(unsigned int n);
};
}

namespace Gff4 {
struct Z { int v; Z() : v(0) {} };
class Template {
public:
    Template(unsigned int id);
    unsigned int templateId;   // +0x0
    int fieldCount;            // +0x4
    int unk8;                  // +0x8
    Z unkC;                  // +0xc
    std::vector<void*> fields; // +0x10
};
}

// FUNCTION: 0x004860C0
Gff4::Template::Template(unsigned int id)
    : templateId(0), fieldCount(0), unk8(0), fields(0)
{
    templateId = id;
}
