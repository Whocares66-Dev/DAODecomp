#pragma once

#include "Online/NameValueMap.h"

namespace XMLParser3000
{
class TextBuffer
{
  public:
    int capacity;
    int length;
    wchar_t *buffer;
    void Release();
};

class XMLNodeBuilder
{
  public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(Online::NameValueMap *attributeMap);
    virtual XMLNodeBuilder *StartChildElement(const wchar_t *name, Online::NameValueMap *attributeMap);
    virtual bool EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child, bool *handled);
    virtual void AppendText(const wchar_t *text, int count);
    virtual void EndElement(const wchar_t *name);
    TextBuffer XMLNodeBuilder_data;
};
} // namespace XMLParser3000
