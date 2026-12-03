#pragma once
#include "NXU/TiXmlBase.h"

namespace NXU
{
class TiXmlDocument;

class TiXmlAttribute : public TiXmlBase
{
  public:
    TiXmlAttribute();
    TiXmlAttribute(const char *name, const char *value);
    virtual ~TiXmlAttribute();
    virtual void Print(NXU_FILE *file, int indent) const;
    virtual const char *Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding);
    virtual void StreamOut(TiXmlOutStream *out) const;
    void SetValue(const char *value);
    TiXmlAttribute *Next();

    TiXmlDocument *document; // +0x10
    TiXmlString name;
    TiXmlString value;
    TiXmlAttribute *prev;
    TiXmlAttribute *next;
};
class TiXmlAttributeSet
{
  public:
    __forceinline TiXmlAttribute *First()
    {
        return sentinel.next == &sentinel ? 0 : sentinel.next;
    }
    void Remove(TiXmlAttribute *attribute);
    const TiXmlAttribute *Find(const TiXmlString &name) const;
    TiXmlAttribute *Find(const TiXmlString &name);
    TiXmlAttribute sentinel;
};
} // namespace NXU
