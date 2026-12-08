#pragma once
#include <stddef.h>
#include "XMLParser2/SimpleXMLBuilder.h"

namespace Online
{
class NameValueMap;
}
namespace ECBase { template <class T> class ECDynArray; }

namespace GUI
{
class ScaleformAtlas;
}

class ScaleformAtlasReader : public XMLParser2::SimpleXMLBuilder
{
  public:
    ScaleformAtlasReader(ECBase::ECString *xmlName, GUI::ScaleformAtlas *atlas,
                         ECBase::ECDynArray<ECBase::ECString> *textureNames); // 0x005265E0
    virtual ~ScaleformAtlasReader();          // 0x00526620
    virtual void StartElement(const ECBase::ECString &elementName,
                              Online::NameValueMap &attributes); // 0x00526E80

    // LoadAtlasFile calls this folded wrapper for virtual slot 1 (Parse, 0x00852060).
    __declspec(noinline) bool ParseAtlas() // 0x00442940
    {
        return Parse();
    }

    GUI::ScaleformAtlas *atlas;                         // +0x44
    ECBase::ECDynArray<ECBase::ECString> *textureNames; // +0x48
};
