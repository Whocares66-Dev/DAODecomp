#pragma once

namespace XMLParser2
{
class XMLAttributes;
}
namespace XMLParser3000
{
class TextBuffer
{
  public:
    int capacity;
    int length;
    unsigned short *buffer;
    void Release();
};

class XMLNodeBuilder
{
  public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(XMLParser2::XMLAttributes *attributeMap);
    virtual void *StartChildElement(const wchar_t *name, XMLParser2::XMLAttributes *attributeMap);
    virtual bool EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child, bool *handled);
    virtual void AppendText(void *text, int count);
    virtual void EndElement(const wchar_t *name);
    TextBuffer XMLNodeBuilder_data;
};
} // namespace XMLParser3000
