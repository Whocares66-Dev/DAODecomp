#include <string.h>
#include <intrin.h>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/Template.h"     // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"    // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)

namespace std
{
template <> class vector<Gff4::FieldEntry, allocator<Gff4::FieldEntry> >
{
  public:
    int unk0;
    Gff4::FieldEntry *first;
    Gff4::FieldEntry *last;
    Gff4::FieldEntry *end;
    vector(unsigned int n = 0);
    void push_back(const Gff4::FieldEntry *value);
    void _Tidy() throw();
    ~vector() throw()
    {
        _Tidy();
    }
};
template <> class vector<Gff4::Template, allocator<Gff4::Template> >
{
  public:
    int unk0;
    Gff4::Template *first;
    Gff4::Template *last;
    Gff4::Template *end;
    vector(unsigned int n = 0);
    void _Reserve(unsigned int count);
    void push_back(const Gff4::Template *value);
    void _Tidy() throw();
    ~vector() throw()
    {
        _Tidy();
    }
};
} // namespace std

namespace Gff4
{
struct Header
{
    int v[7];
};
struct InputTemplate
{
    struct
    {
        unsigned int templateId;
        int fieldCount;
        int unk8;
        int unkC;
    } head;
    std::vector<Gff4::FieldEntry> fields;
    InputTemplate() : head(), fields(0)
    {
    }
};
class File
{
  public:
    char pad0[0x1c];
    std::vector<Template> templates;
    bool ReadTemplates(const void *data, unsigned int size);
};
} // namespace Gff4

// FUNCTION: 0x004DEF20
bool Gff4::File::ReadTemplates(const void *data, unsigned int size)
{
    unsigned int viewData[2];
    ImageView &view = reinterpret_cast<ImageView &>(viewData);
    view.unk0 = (unsigned int)data;
    view.unk4 = size;
    memcpy((void *)this, (const void *)view.unk0, sizeof(Header));
    unsigned int count = ((const unsigned int *)view.unk0)[5];
    templates._Reserve(count);
    unsigned int index = 0;
    if (count > 0)
    {
        do
        {
            TemplateView tv;
            view.GetTemplateView(&tv, index);
            unsigned int fi = 0;
            {
                InputTemplate t;
                t.head.templateId = tv.GetLabel();
                t.head.unkC = tv.GetStructSize();
                unsigned int fieldCount = (unsigned int)tv.GetFieldCount();
                if (fieldCount > 0)
                {
                    do
                    {
                        void *value = tv.GetFieldByIndex((int)fi);
                        t.fields.push_back((const Gff4::FieldEntry *)value);
                        unsigned int n = t.fields.first == 0 ? 0 : t.fields.last - t.fields.first;
                        t.head.fieldCount = n;
                        ++fi;
                    } while (fi < fieldCount);
                }
                templates.push_back(reinterpret_cast<const Template *>(&t));
            }
            ++index;
        } while (index < count);
    }
    return true;
}
