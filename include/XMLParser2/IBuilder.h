#pragma once

namespace XMLParser2
{
class IBuilder
{
  public:
    // empty and inline: derived destructors store this vftable themselves
    // (MaterialBuilderXML2 0x0050C740 at 0x0050C79F); 0x0057F970 is the
    // out-of-line copy the link emits for the few callers that do not inline it
    virtual ~IBuilder()
    {
    }
    virtual void StartElement(unsigned short *name, unsigned short **attrs) = 0;
    virtual void EndElement(unsigned short *name) = 0;
    virtual void CharacterData(const wchar_t *text, int count) = 0;
};
} // namespace XMLParser2
