#include <string.h>
#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)

namespace NXU
{
char *EnumToString(int value);
}

namespace NXU
{
bool StringToEnum(char *, int *);
}

namespace NXU
{
struct Mesh
{
    int pad[16];
    const char *name;
};
class CustomCopy
{
  public:
    void *getConvexMeshFromName(const char *name);
    void customCopyTo(Mesh *dest, Mesh *src);
};
} // namespace NXU

namespace NXU
{
class TiXmlString;
class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut(TiXmlString *out);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C();
    char pad0[0x24];
    TiXmlNode *nextSibling;
};
class TiXmlDocument
{
  public:
    void StreamOut(TiXmlString *out);
    char pad0[0x18];
    TiXmlNode *firstChild;
};
} // namespace NXU

namespace NXU
{
class TiXmlBase
{
  public:
    static void PutString(const TiXmlString &, TiXmlString &);
};
class TiXmlDeclaration
{
  public:
    void StreamOut(TiXmlString *out);
    char pad[0x2c];
    TiXmlString version, encoding, standalone;
};
} // namespace NXU

namespace NXU
{
struct ImportMemoryReadBuffer
{
    int unk00;
    int *unk04; // read cursor: returns *cursor, then advances it by one dword

    int readDword();
};
} // namespace NXU

// From src/ThirdParty_PhysX/0x0089D970_NXU_EnumToString.cpp
// FUNCTION: 0x0089D970 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_SIMULATION_SW";
        break;
    case 1:
        result = "NX_SIMULATION_HW";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089DBF0_NXU_StringToEnum.cpp
// FUNCTION: 0x0089DBF0
bool NXU::StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_CM_AVERAGE"))
        {
            *value = 0;
            result = true;
        }
        else if (!_stricmp(name, "NX_CM_MIN"))
        {
            *value = 1;
            result = true;
        }
        else if (!_stricmp(name, "NX_CM_MULTIPLY"))
        {
            *value = 2;
            result = true;
        }
        else if (!_stricmp(name, "NX_CM_MAX"))
        {
            *value = 3;
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BD000_NXU_CustomCopy_customCopyTo.cpp
// FUNCTION: 0x008BD000
void NXU::CustomCopy::customCopyTo(Mesh *dest, Mesh *src)
{
    dest->name = (const char *)getConvexMeshFromName(src->name);
}

// From src/ThirdParty_PhysX/0x008D6050_NXU_TiXmlDocument_StreamOut.cpp
// FUNCTION: 0x008D6050
void NXU::TiXmlDocument::StreamOut(TiXmlString *out)
{
    for (TiXmlNode *node = firstChild; node; node = node->nextSibling)
    {
        node->StreamOut(out);
        if (node->vf1C())
            break;
    }
}

// From src/ThirdParty_PhysX/0x008D7810_NXU_TiXmlDeclaration_StreamOut.cpp
// FUNCTION: 0x008D7810
void NXU::TiXmlDeclaration::StreamOut(TiXmlString *out)
{
    out->append("<?xml\t", 6);
    if (version.length())
    {
        out->append("version=\"", 9);
        TiXmlBase::PutString(version, *out);
        out->append("\" ", 2);
    }
    if (encoding.length())
    {
        out->append("encoding=\"", 10);
        TiXmlBase::PutString(encoding, *out);
        out->append("\" ", 2);
    }
    if (standalone.length())
    {
        out->append("standalone=\"", 12);
        TiXmlBase::PutString(standalone, *out);
        out->append("\" ", 2);
    }
    out->append("?>", 2);
}

// From src/ThirdParty_PhysX/0x008D8860_NXU_ImportMemoryReadBuffer_readDword.cpp
// FUNCTION: 0x008D8860
int NXU::ImportMemoryReadBuffer::readDword()
{
    int *p = unk04;
    int v = *p;
    unk04 = p + 1;
    return v;
}
