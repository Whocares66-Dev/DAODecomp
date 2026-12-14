#pragma once

namespace GraphicsStructures
{
class XMLBuilder
{
  public:
    XMLBuilder(int value = 4) : builderKind(value)
    {
    }
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes) = 0;
    virtual void Finish() = 0;
    int builderKind;
};
inline XMLBuilder::~XMLBuilder()
{
}
} // namespace GraphicsStructures
