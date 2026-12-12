#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "XMLParser2/SimpleXMLBuilderHelper.h"
#include "XMLParser2/XMLBuilderBase.h"
namespace XMLParser2
{
// Builds over a file or resource: SimpleXMLBuilderHelper at +0 (primary vftable
// 0x00B2B6E0: destructor, Parse), XMLBuilderBase at +0x10 (vftable 0x00B2B6C0),
// the file name +0x18 and the open-element stack +0x34.
class SimpleXMLBuilder : private SimpleXMLBuilderHelper, public XMLBuilderBase
{
  public:
    SimpleXMLBuilder(const ECBase::ECString &name, bool fromResources, void *);
    virtual ~SimpleXMLBuilder();
    virtual bool Parse();
    virtual void StartElement(const wchar_t *name, const wchar_t **attrs);
    virtual void EndElement(const wchar_t *name);
    ECBase::ECString text;
    ECBase::ECDynArray<ECBase::ECString> stack;
};
} // namespace XMLParser2
