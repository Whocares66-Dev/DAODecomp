#pragma once
#include <vector>
#include <utility>
#include "ECBase/ECString.h"
#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"

namespace Online
{
class NameValueMap;
}
class XML_Document_Node : public XMLParser3000::XMLNodeBuilder
{
  public:
    XML_Document_Node();
    virtual ~XML_Document_Node();
    virtual void ReadAttributes(Online::NameValueMap *);
    virtual void *StartChildElement(const wchar_t *, Online::NameValueMap *);
    virtual bool EndChildElement(const wchar_t *, XMLParser3000::XMLNodeBuilder *, bool *);
    virtual void AppendText(void *, int);
    void AppendText(const wchar_t *, unsigned int);
    void *StartChildElement(wchar_t *, void *);
    void *GetName(void *);
    ECBase::ECString GetName(); // 0x00596940: returns the name by value
    void *GetText(void *);
    ECBase::ECString GetText(); // 0x00596960: returns the text by value
    ECBase::ECString &GetAttribute(const ECBase::ECString &, ECBase::ECString &);
    bool HasDescendant(const ECBase::ECString *);
    void AddAttribute(const ECBase::ECString *, const ECBase::ECString *);
    ECBase::ECString XML_Document_Node_data;
    std::vector<std::pair<ECBase::ECString, ECBase::ECString> > attributes;
    std::vector<XML_Document_Node *> children;
    ECBase::ECString text;
};
