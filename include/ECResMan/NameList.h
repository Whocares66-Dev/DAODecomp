#pragma once
#include "ECBase/ECList.h"
#include "ECBase/ECString.h"

namespace ECResMan
{
class NameList : public ECBase::ECList<ECBase::ECString>
{
  public:
    NameList(ECBase::ECString fallback);          // 0x004DFA60
    ~NameList();                                  // 0x004DFAE0
    bool Contains(const ECBase::ECString &value); // 0x004E66D0
    void Splice(NameList *other);                 // 0x004E6A60
};
} // namespace ECResMan
