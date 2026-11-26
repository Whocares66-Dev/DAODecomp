#pragma once
#include "ECBase/ECDynArray.h"
#include "XMLParser2/IBuilder.h"

namespace XMLParser2 {
class ExpatParser {
public:
    void* parser;
    ECBase::ECDynArray<IBuilder*> builders;
    void EndElement(const wchar_t* name);  // 0x00851850
};
}
