#include <ctype.h>
#include <string.h>
#include "NXU/TiXmlString.h"
#include "NXU/TiXmlParsingData.h"

// Parsing also needs the polymorphic attribute declaration below.
#define TiXmlAttribute TiXmlAttributeStorage
#include "NXU/TiXmlAttributeSet.h"
#undef TiXmlAttribute

class TiXmlAttribute;
class TiXmlAttributeSet
{
  public:
    void Add(TiXmlAttribute *);
};
class TiXmlBase
{
  public:
    static const char *SkipWhiteSpace(const char *, int);
};
namespace NXU
{
class TiXmlDocument;
class TiXmlBase
{
  public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual const char *Parse(const char *, TiXmlParsingData *, int) = 0;
    virtual void StreamOut() = 0;
    int row, col, unkC;
    TiXmlDocument *document;
    static const char *ReadName(const char *, TiXmlString *, int);
    static bool StringEqual(const char *, const char *, bool, int);
    TiXmlBase()
    {
        col = -1;
        row = -1;
        unkC = 0;
    }
};
class TiXmlNode : public TiXmlBase
{
  public:
    TiXmlDocument *GetDocument();
    void SetValue(const char *);
    char pad14[12];
    TiXmlString value;
    char pad24[8];
};
class TiXmlDocument : public TiXmlNode
{
  public:
    void SetError(int err, const char *loc, TiXmlParsingData *data, int enc);
    bool error;
    int errorId;
    TiXmlString errorDesc;
    int unk38;
    TiXmlCursor errorLocation;
};
class TiXmlUnknown : public TiXmlNode
{
  public:
    const char *Parse(const char *p, TiXmlParsingData *data, int encoding);
};
class TiXmlAttribute : public TiXmlBase
{
  public:
    TiXmlString name, value;
    TiXmlAttribute *prev;
    TiXmlAttribute *next;
    void SetValue(const char *);
    TiXmlAttribute()
    {
        document = 0;
        next = 0;
        prev = 0;
    }
    virtual ~TiXmlAttribute();
    virtual void Print();
    virtual const char *Parse(const char *, TiXmlParsingData *, int);
    virtual void StreamOut();
};
typedef char CheckAttributeStorageSize[sizeof(TiXmlAttribute) == sizeof(TiXmlAttributeStorage) ? 1 : -1];
#pragma comment(                                                                                                       \
    linker,                                                                                                            \
    "/alternatename:?Find@TiXmlAttributeSet@NXU@@QBEPAVTiXmlAttributeStorage@2@ABVTiXmlString@2@@Z=?Find@TiXmlAttributeSet@NXU@@QBEPAVTiXmlAttribute@2@ABVTiXmlString@2@@Z")
TiXmlString operator+(const char *, const TiXmlString &);
TiXmlString operator+(const TiXmlString &, const char *);
class TiXmlElement : public TiXmlNode
{
  public:
    TiXmlAttributeSet attributeSet;
    const char *FUN_008DEC80(const char *, TiXmlParsingData *, int);
    const char *Parse(const char *, TiXmlParsingData *, int);
};
class TiXmlDeclaration : public TiXmlNode
{
  public:
    TiXmlString version;
    TiXmlString encoding;
    TiXmlString standalone;
    const char *Parse(const char *, TiXmlParsingData *, int);
};
} // namespace NXU
__forceinline void AssignString(NXU::TiXmlString &a, const NXU::TiXmlString &b)
{
    a.assign(b.data(), b.length());
}
extern const int DAT_00B39A68[];
extern const char *DAT_00c14f60[];

namespace NXU
{

} // namespace NXU

// FUNCTION: 0x008DF220
const char *NXU::TiXmlElement::Parse(const char *p, TiXmlParsingData *data, int encoding)
{
    p = ::TiXmlBase::SkipWhiteSpace(p, encoding);
    TiXmlDocument *document = GetDocument();
    if (!p || !*p)
    {
        if (document)
            document->SetError(4, 0, 0, encoding);
        return 0;
    }
    if (data)
    {
        data->Stamp(p, encoding);
        row = data->cursor.row;
        col = data->cursor.col;
    }
    if (*p != '<')
    {
        if (document)
            document->SetError(4, p, data, encoding);
        return 0;
    }
    p = ::TiXmlBase::SkipWhiteSpace(p + 1, encoding);
    const char *pErr;
    pErr = p;
    p = TiXmlBase::ReadName(p, &value, encoding);
    if (!p || !*p)
    {
        if (document)
            document->SetError(5, pErr, data, encoding);
        return 0;
    }
    static TiXmlString endTag;
    AssignString(endTag, "</" + value + ">");
    while (p && *p)
    {
        const char *pWithWhiteSpace = p;
        p = ::TiXmlBase::SkipWhiteSpace(p, encoding);
        if (!p || !*p)
        {
            if (document)
                document->SetError(7, pWithWhiteSpace, data, encoding);
            return 0;
        }
        if (*p == '/')
        {
            ++p;
            if (*p != '>')
            {
                if (document)
                    document->SetError(8, p, data, encoding);
                return 0;
            }
            return p + 1;
        }
        if (*p == '>')
        {
            p = FUN_008DEC80(p + 1, data, encoding);
            if (!p || !*p)
                return 0;
            if (TiXmlBase::StringEqual(p, endTag.data(), false, encoding))
                return p + endTag.length();
            if (document)
                document->SetError(9, p, data, encoding);
            return 0;
        }
        TiXmlAttribute *attrib = new TiXmlAttribute();
        if (!attrib)
        {
            if (document)
                document->SetError(3, pWithWhiteSpace, data, encoding);
            return 0;
        }
        attrib->document = document;
        const char *pAttribute = p;
        p = attrib->Parse(p, data, encoding);
        if (!p || !*p)
        {
            if (document)
                document->SetError(4, pAttribute, data, encoding);
            delete attrib;
            return 0;
        }
        TiXmlAttributeStorage *node = attributeSet.Find(reinterpret_cast<TiXmlAttributeStorage *>(attrib)->name);
        if (!node)
            reinterpret_cast< ::TiXmlAttributeSet *>(&attributeSet)->Add(reinterpret_cast< ::TiXmlAttribute *>(attrib));
        else
        {
            reinterpret_cast<TiXmlAttribute *>(node)->SetValue(attrib->value.data());
            delete attrib;
            return 0;
        }
    }
    return p;
}

static __forceinline bool IsWhiteSpaceChar(char c)
{
    return isspace((unsigned char)c) || c == '\n' || c == '\r';
}

