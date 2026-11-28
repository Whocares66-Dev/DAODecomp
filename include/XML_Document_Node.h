#pragma once
#include <vector>
#include <utility>
#include "ECBase/ECString.h"
#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"
class XML_Document_Node : public XMLParser3000::XMLNodeBuilder
{
  public:
    XML_Document_Node();
    virtual ~XML_Document_Node();
    virtual void ReadAttributes(void *);
    virtual void *StartChildElement(const wchar_t *, void *);
    virtual bool EndChildElement(const wchar_t *, void *, bool *);
    virtual void AppendText(void *, int);
    void AppendText(const wchar_t *, unsigned int);
    void *StartChildElement(wchar_t *, void *);
    void *GetName(void *);
    ECBase::ECString GetName(); // 0x00596940: returns the name by value
    void *GetText(void *);
    ECBase::ECString GetText(); // 0x00596960: returns the text by value
    ECBase::ECString &GetAttribute(const ECBase::ECString &, ECBase::ECString &);
    bool HasDescendant(const void *);
    void AddAttribute(const void *, const void *);
    ECBase::ECString XML_Document_Node_data;
    std::vector<std::pair<ECBase::ECString, ECBase::ECString> > attributes;
    std::vector<XML_Document_Node *> children;
    ECBase::ECString text;
};
