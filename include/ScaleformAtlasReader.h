#pragma once
#include <stddef.h>
#include "XMLParser2/SimpleXMLBuilder.h"

#include "Online/NameValueMap.h"
namespace ECBase
{
template <class T> class ECDynArray;
}

namespace GUI
{
class ScaleformAtlas;
}

class ScaleformAtlasReader : public XMLParser2::SimpleXMLBuilder
{
  public:
    ScaleformAtlasReader(const ECBase::ECString &xmlName, GUI::ScaleformAtlas *atlas,
                         ECBase::ECDynArray<ECBase::ECString> *textureNames); // 0x005265E0
    virtual ~ScaleformAtlasReader();                                          // 0x00526620
    virtual void StartElement(const ECBase::ECString &elementName,
                              Online::NameValueMap &attributes); // 0x00526E80

    // Calls virtual slot 1 (Parse, 0x00852060); LoadAtlasFile calls it out of line.
    bool ParseAtlas(); // 0x00442940

    GUI::ScaleformAtlas *atlas;                         // +0x44
    ECBase::ECDynArray<ECBase::ECString> *textureNames; // +0x48
};
