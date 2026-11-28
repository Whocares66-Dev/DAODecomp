#include <string.h>
#include <stdio.h>
#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)

namespace NXU
{
char *EnumToString(int value);
}

namespace NXU
{
bool StringToEnum(char *name, int *value);
}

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
    const char *getNameFromSkeleton(void *skeleton);
};
} // namespace NXU

void FUN_008C1A60(FILE *f, const char *s);

namespace NXU
{

class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print(FILE *cfile, int depth);
    char pad0[0x28 - 4];
    TiXmlNode *nextSibling;
};

class TiXmlDocument
{
  public:
    void Print(FILE *cfile, int depth);
    char pad0[0x18];
    TiXmlNode *firstChild;
};

} // namespace NXU

namespace NXU
{
extern unsigned DAT_00b39a60;
static __forceinline unsigned Find(const TiXmlString &text, char ch)
{
    if (text.length() > 0)
    {
        const char *p = text.data();
        while (*p)
        {
            if (*p == ch)
                return p - text.data();
            ++p;
        }
    }
    return DAT_00b39a60;
}
class TiXmlBase
{
  public:
    static void PutString(const TiXmlString &, TiXmlString &);
    char pad[0x14];
};
class TiXmlAttribute : public TiXmlBase
{
  public:
    TiXmlString name, value;
    void StreamOut(TiXmlString *out);
};
} // namespace NXU

namespace NXU
{

class ImportMemoryReadBuffer
{
  public:
    int pad0;
    unsigned short *cursor; // +0x4
    unsigned short readWord();
};

} // namespace NXU

// From src/ThirdParty_PhysX/0x0089D8F0_NXU_EnumToString.cpp
// FUNCTION: 0x0089D8F0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_TIMESTEP_FIXED";
        break;
    case 1:
        return "NX_TIMESTEP_VARIABLE";
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089DA40_NXU_StringToEnum.cpp
// FUNCTION: 0x0089DA40
bool NXU::StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_TP_HIGH"))
        {
            *value = 0;
            result = true;
        }
        else if (!_stricmp(name, "NX_TP_ABOVE_NORMAL"))
        {
            *value = 1;
            result = true;
        }
        else if (!_stricmp(name, "NX_TP_NORMAL"))
        {
            *value = 2;
            result = true;
        }
        else if (!_stricmp(name, "NX_TP_BELOW_NORMAL"))
        {
            *value = 3;
            result = true;
        }
        else if (!_stricmp(name, "NX_TP_LOW"))
        {
            *value = 4;
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BCD70_NXU_CustomCopy_getNameFromSkeleton.cpp
// FUNCTION: 0x008BCD70
const char *NXU::CustomCopy::getNameFromSkeleton(void *skeleton)
{
    const char *result = 0;
    Collection *c = collection;
    if (c && skeleton)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->last - c->first))
        {
            SkeletonEntry **p = *(SkeletonEntry * *volatile *)&c->first;
            do
            {
                SkeletonEntry *entry = *p;
                if (entry->skeleton == skeleton)
                {
                    result = entry->name;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->last - c->first));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008D6010_NXU_TiXmlDocument_Print.cpp
// FUNCTION: 0x008D6010
void NXU::TiXmlDocument::Print(FILE *cfile, int depth)
{
    for (NXU::TiXmlNode *n = this->firstChild; n != 0; n = n->nextSibling)
    {
        n->Print(cfile, depth);
        FUN_008C1A60(cfile, "\n");
    }
}

// From src/ThirdParty_PhysX/0x008D7610_NXU_TiXmlAttribute_StreamOut.cpp
// FUNCTION: 0x008D7610
void NXU::TiXmlAttribute::StreamOut(TiXmlString *out)
{
    if (Find(value, '"') != DAT_00b39a60)
    {
        PutString(name, *out);
        out->append("=", 1);
        out->append("'", 1);
        PutString(value, *out);
        out->append("'", 1);
    }
    else
    {
        PutString(name, *out);
        out->append("=", 1);
        out->append("\"", 1);
        PutString(value, *out);
        out->append("\"", 1);
    }
}

// From src/ThirdParty_PhysX/0x008D8850_NXU_ImportMemoryReadBuffer_readWord.cpp
// FUNCTION: 0x008D8850
unsigned short NXU::ImportMemoryReadBuffer::readWord()
{
    unsigned short *p = this->cursor;
    unsigned short v = *p;
    this->cursor = p + 1;
    return v;
}
