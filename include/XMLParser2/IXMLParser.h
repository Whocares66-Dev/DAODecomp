#pragma once

namespace XMLParser2
{
class IXMLParser
{
  public:
    virtual ~IXMLParser()
    {
    }
    virtual bool Parse() = 0;
    virtual void *GetExpatParser() = 0;
};

IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
void __cdecl DestroyXMLParser(IXMLParser *parser);
} // namespace XMLParser2
