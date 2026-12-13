#pragma once
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IBuilder.h"
#include "XMLParser2/IXMLParser.h"
#include "ECBase/ECString.h"

#include "Online/NameValueMap.h"

class WideStringStream;

namespace XMLParser2
{

// The expat-driven builder base. vftable 0x00B2B6EC, 7 slots: IBuilder's four
// (slot 0 is IBuilder's own destructor 0x004727E0: this class adds no
// destructor), then three empty hooks the raw handlers forward to, each an
// overload of its raw handler's name (slot 4's name follows
// ScaleformAtlasReader::StartElement 0x00526E80, which fills it). 8 bytes: the
// constructor 0x00852480 writes the vftable at +0 and the expat parser at +4.
class XMLBuilderBase : public IBuilder
{
  public:
    // 0x00852480: takes the parser's expat handle (IXMLParser slot 2), resets it,
    // sets itself as the user data and installs the three static callbacks
    explicit XMLBuilderBase(IXMLParser *source);

    virtual void StartElement(const wchar_t *name,
                              const wchar_t **attrs); // 0x008525E0: builds Online::NameValueMap
    virtual void EndElement(const wchar_t *name);     // 0x00852410
    virtual void CharacterData(const wchar_t *text,
                               int count); // 0x00852530: into a WideStringStream
    // slots 4-6: empty here (folded with Stub::NoOp_8 0x00738C90 and Stub::NoOp_4
    // 0x00455850)
    virtual void StartElement(const ECBase::ECString &name, Online::NameValueMap &attrs)
    {
    }
    virtual void EndElement(const ECBase::ECString &name)
    {
    }
    virtual void CharacterData(WideStringStream &text)
    {
    }

    static void XMLCALL StartElementCallback(void *userData, const XML_Char *name,
                                             const XML_Char **attrs); // 0x008523F0
    static void XMLCALL EndElementCallback(void *userData,
                                           const XML_Char *name); // 0x005076E0
    static void XMLCALL CharacterDataCallback(void *userData, const XML_Char *text,
                                              int count); // 0x00472490

  protected:
    XML_Parser parser; // +4: the expat parser (IXMLParser::GetExpatParser)
};
} // namespace XMLParser2
