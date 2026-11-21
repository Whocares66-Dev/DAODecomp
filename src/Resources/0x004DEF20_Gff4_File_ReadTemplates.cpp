#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace Input {
struct Binding { int a; int b; int c; };
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    vector(unsigned int n = 0);
    void _Reserve(unsigned int count);
    void push_back(const T* value);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace Gff4 {
struct Header {
    int v[7];
};

struct Template {
    struct { int label, numFields, unk8, structSize; } head;
    std::vector<Input::Binding> fields;
    Template() : head(), fields(0) {}
};

class TemplateView {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int GetLabel();
    int GetStructSize();
    int GetFieldCount() const;
    void* GetFieldByIndex(int index);
};

class ImageView {
public:
    const void* data;
    unsigned int size;
    void* GetTemplateView(void* out, unsigned int index);
};

class File {
public:
    char pad0[0x1c];
    std::vector<Template> templates;
    bool ReadTemplates(const void* data, unsigned int size);
};
}

// FUNCTION: 0x004DEF20
bool Gff4::File::ReadTemplates(const void* data, unsigned int size)
{
    ImageView view;
    view.data = data;
    view.size = size;
    memcpy(this, view.data, sizeof(Header));
    unsigned int count = ((const unsigned int*)view.data)[5];
    templates._Reserve(count);
    unsigned int index = 0;
    if (count > 0) {
        do {
            TemplateView tv;
            view.GetTemplateView(&tv, index);
            unsigned int fi = 0;
            { Template t;
            t.head.label = tv.GetLabel();
            t.head.structSize = tv.GetStructSize();
            unsigned int fieldCount = (unsigned int)tv.GetFieldCount();
            if (fieldCount > 0) {
                do {
                    void* value = tv.GetFieldByIndex((int)fi);
                    t.fields.push_back((const Input::Binding*)value);
                    unsigned int n = t.fields.first == 0 ? 0 : t.fields.last - t.fields.first;
                    t.head.numFields = n;
                    ++fi;
                } while (fi < fieldCount);
            }
            templates.push_back(&t);

            }
            ++index;
        } while (index < count);
    }
    return true;
}


