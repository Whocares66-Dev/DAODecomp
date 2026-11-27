#pragma once
#include "ECBase/ECList.h"
#include "ECBase/ECString.h"

namespace ECResMan {
class NameList : public ECBase::ECList<ECBase::ECString> {
public:
    NameList(ECBase::ECString fallback);  // 0x004DFA60
    ~NameList();                          // 0x004DFAE0
};
}
