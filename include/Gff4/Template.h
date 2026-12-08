#pragma once
#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"
namespace Gff4
{
struct Z
{
    int v;
    Z() : v(0)
    {
    }
};
struct FieldType
{
    union {
        unsigned int value;
        struct
        {
            unsigned int lo : 16;
            unsigned int rest : 16;
        };
    };
    FieldType() : value(0)
    {
    }
    FieldType(unsigned int v) : value(v)
    {
    }
    FieldType(const FieldType &t) : value(t.value)
    {
    }
    bool Flag() const
    {
        return ((value >> 0x1d) & 1) != 0;
    }
};
struct FieldEntry
{
    int a;
    int b;
    int c;
};
} // namespace Gff4
namespace Gff4
{
class Template;
struct View
{
    int z0;
    int z1;
    const Template *owner;
    const FieldEntry *field;
    View(const Template *o, const FieldEntry *f) : owner(o), field(f)
    {
        z0 = 0;
        z1 = 0;
    }
};
// the template's fixed words, value-initialised (zeroed) by Template's
// constructor
struct TemplateHeader
{
    unsigned int templateId;
    unsigned int fieldCount;
    int fieldOffset;
    unsigned int structSize;
};
// 0x004D5150: the four header words compared
bool operator==(const TemplateHeader &a, const TemplateHeader &b);

class Template : public TemplateHeader
{
  public:
    // inline in the exe (e.g. AIMaster::DefineSaveStruct 0x0064B4D0): the four
    // header words zeroed, the field array built through ECDynArray's count
    // constructor 0x008676D0, then the id stored
    Template() : TemplateHeader(), fields(0)
    {
    } // the default element (ECDynArray<Template>(n) 0x004DECD0)
    Template(unsigned int id) : TemplateHeader(), fields(0)
    {
        templateId = id;
    }
    void AddField(unsigned int id, FieldType typeWord)
    {
        if (typeWord.lo != 0xffff || typeWord.Flag())
        {
            Field b = Field();
            b.typeWord = typeWord.value;
            b.label = id;
            fields.push_back(b);
            fieldCount = fields.size();
        }
    }
    View GetView() const;
    void AddField(unsigned int id, FieldType type, int offset); // 0x004DC150
    // the template's fields, each {label, type word, offset} (Template::AddField
    // 0x004860F0 pushes {id, type, 0}, 0x004DC150 {id, type, offset}; the count
    // constructor 0x008676D0 resizes with a zeroed element)
    ECBase::ECDynArray<Field> fields;
    // std::find's test (0x004DB380): the header words, then the field arrays (0x004DA850)
    bool operator==(const Template &other)
    {
        return static_cast<const TemplateHeader &>(*this) == static_cast<const TemplateHeader &>(other) &&
               fields == other.fields;
    }
};

// the save schemas' form: the type word passed as a plain word and the
// FieldType built in 0x004860F0's argument slot
inline void AddField(Template &t, unsigned int id, const unsigned int &typeWord)
{
    t.AddField(id, FieldType(typeWord));
}
} // namespace Gff4
