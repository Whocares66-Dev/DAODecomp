namespace std {
template<class T> struct vector {
    void* unk0;
    T* first;
    T* last;
    void push_back(const T& value);
};
}

namespace Gff4 {
struct FieldType {
    union {
        unsigned int value;
        struct {
            unsigned int lo : 16;
            unsigned int rest : 16;
        };
    };
    bool Flag() const { return ((value >> 0x1d) & 1) != 0; }
};
struct Binding {
    unsigned int id;
    FieldType type;
    unsigned int zero;
};
class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
    unsigned int templateId;   // +0x0
    int fieldCount;            // +0x4
    int unk8;                  // +0x8
    int unkC;                  // +0xc
    std::vector<Binding> fields; // +0x10
};
}

// FUNCTION: 0x004860F0
void Gff4::Template::AddField(unsigned int id, FieldType typeWord)
{
    if (typeWord.lo != 0xffff || typeWord.Flag()) {
        Binding b = Binding();
        b.type = typeWord;
        b.id = id;
        std::vector<Binding>* v = &fields;
        v->push_back(b);
        Binding* p = v->first;
        if (p == 0) {
            fieldCount = 0;
            return;
        }
        fieldCount = ((int)v->last - (int)p) / 12;
    }
}
