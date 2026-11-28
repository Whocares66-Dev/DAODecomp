#include <string.h>
#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)
#include <stdio.h>

namespace NXU
{
char *EnumToString(int value);
}

namespace NXU
{
bool StringToEnum(char *name, int *value);
}
int _stricmp(const char *a, const char *b);

namespace NXU
{
struct Item
{
    unsigned a, b, c, d;
};
struct Array
{
    Item *first;
    Item *last;
};
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void store(const Array &values, const char *name, bool attribute);
};
} // namespace NXU

namespace NXU
{
typedef struct
{
    int pad0[10];
    const char *name;
    int pad2c;
    void *skeleton;
} SkeletonEntry;
typedef struct
{
    int pad0[24];
    SkeletonEntry **first;
    SkeletonEntry **volatile last;
} Collection;
class CustomCopy
{
  public:
    Collection *collection;
    void *getSkeletonFromName(const char *name);
};
} // namespace NXU

#pragma intrinsic(strlen)
namespace NXU
{
class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual TiXmlNode *Clone();
    void CopyTo(TiXmlNode *) const;
    void LinkEndChild(TiXmlNode *);
    char pad04[0x14];
    TiXmlNode *firstChild;
    char pad1C[0xC];
    TiXmlNode *nextSibling;
};
class TiXmlDocument : public TiXmlNode
{
  public:
    void CopyTo(TiXmlDocument *) const;
    bool error;
    char pad2D[3];
    int errorId;
    TiXmlString errorDesc;
};
} // namespace NXU

namespace NXU
{
extern unsigned DAT_00b39a60;
static __forceinline unsigned find(const TiXmlString &s, char ch)
{
    if (s.length() > 0)
    {
        const char *p = s.data();
        while (*p)
        {
            if (*p == ch)
                return p - s.data();
            ++p;
        }
    }
    return DAT_00b39a60;
}
class TiXmlBase
{
  public:
    static void PutString(const TiXmlString &, TiXmlString *);
    char pad[0x14];
};
void nxu_fprintf(FILE *, const char *, ...);
class TiXmlAttribute : public TiXmlBase
{
  public:
    TiXmlString name, value;
    void Print(FILE *, int) const;
};
} // namespace NXU

namespace NXU
{

class TiXmlText
{
  public:
    TiXmlText(const char *s);
    void CopyTo(TiXmlText *target) const;
    TiXmlText *Clone() const;
    char pad0[0x30];
};

// From src/ThirdParty_PhysX/0x0089D6B0_NXU_EnumToString.cpp
// FUNCTION: 0x0089D6B0 NXU::EnumToString
char *EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_HF_NO_BOUNDARY_EDGES";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089D990_NXU_StringToEnum.cpp
// FUNCTION: 0x0089D990 NXU::StringToEnum
bool StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name != 0)
    {
        if (_stricmp(name, "NX_SIMULATION_SW") == 0)
        {
            *value = 0;
            result = true;
        }
        else if (_stricmp(name, "NX_SIMULATION_HW") == 0)
        {
            *value = 1;
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BB0E0_NXU_SchemaBlock_store.cpp
// FUNCTION: 0x008BB0E0
void NXU::SchemaBlock::store(const Array &values, const char *name, bool attribute)
{
    int count = unk28 + 1;
    for (int i = 0; i < count; ++i)
        add(0, "  ");
    add(0, "<%s>", name);
    unsigned lines = 0;
    bool newline = false;
    for (unsigned i = 0; i < (unsigned)(values.last - values.first); ++i)
    {
        const Item &v = values.first[i];
        add(0, "%u %u %u %u  ", v.a, v.b, v.c, v.d);
        if (((i + 1) & 3) == 0)
        {
            add(0, "\r\n");
            int n = unk28 + 2;
            for (int j = 0; j < n; ++j)
                add(0, "  ");
            ++lines;
            newline = true;
        }
        else
            newline = false;
    }
    if (!newline && lines)
    {
        add(0, "\r\n");
        int n = unk28 + 1;
        for (int j = 0; j < n; ++j)
            add(0, "  ");
    }
    add(0, "</%s>\r\n", name);
}

// From src/ThirdParty_PhysX/0x008BCCE0_NXU_CustomCopy_getSkeletonFromName.cpp
// FUNCTION: 0x008BCCE0
void *NXU::CustomCopy::getSkeletonFromName(const char *name)
{
    void *result = 0;
    Collection *c = collection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            SkeletonEntry **p = *(SkeletonEntry * *volatile *)&c->first;
            do
            {
                SkeletonEntry *entry = *p;
                if (strcmp(entry->name, name) == 0)
                {
                    result = entry->skeleton;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008D5FB0_NXU_TiXmlDocument_CopyTo.cpp
// FUNCTION: 0x008D5FB0
void NXU::TiXmlDocument::CopyTo(TiXmlDocument *target) const
{
    TiXmlNode::CopyTo(target);
    target->error = error;
    const char *s = errorDesc.data();
    target->errorDesc.assign(s, (unsigned)strlen(s));
    for (TiXmlNode *node = firstChild; node; node = node->nextSibling)
        target->LinkEndChild(node->Clone());
}

// From src/ThirdParty_PhysX/0x008D6B20_NXU_TiXmlAttribute_Print.cpp
// FUNCTION: 0x008D6B20
void NXU::TiXmlAttribute::Print(FILE *file, int depth) const
{
    TiXmlString n, v;
    TiXmlBase::PutString(name, &n);
    TiXmlBase::PutString(value, &v);
    if (find(value, '"') == DAT_00b39a60)
        nxu_fprintf(file, "%s=\"%s\"", n.data(), v.data());
    else
        nxu_fprintf(file, "%s='%s'", n.data(), v.data());
}

// From src/ThirdParty_PhysX/0x008D7780_NXU_TiXmlText_Clone.cpp
// FUNCTION: 0x008D7780
TiXmlText *TiXmlText::Clone() const
{
    TiXmlText *clone = new TiXmlText("");
    if (clone == 0)
    {
        return 0;
    }
    CopyTo(clone);
    return clone;
}

} // namespace NXU
