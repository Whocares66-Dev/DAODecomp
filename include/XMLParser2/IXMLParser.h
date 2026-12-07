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
} // namespace XMLParser2
