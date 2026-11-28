#pragma once

namespace GraphicsStructures
{
class XMLBuilder
{
  public:
    XMLBuilder(int value = 4) : unk4(value)
    {
    }
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes) = 0;
    virtual void Finish() = 0;
    int unk4;
};
#ifndef XMLBUILDER_OUT_OF_LINE
inline XMLBuilder::~XMLBuilder()
{
}
#endif
} // namespace GraphicsStructures
