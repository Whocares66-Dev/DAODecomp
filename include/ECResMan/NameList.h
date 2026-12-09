#pragma once
#include "Core/ListQueue.h"
#include "ECBase/ECString.h"

namespace ECBase
{
// Expanded in NameList's destructor 0x004DFAE0, where VC8 calls the primary's plain inline body out of line.
template <> __forceinline ECList<ECString>::~ECList()
{
}
} // namespace ECBase

namespace Core
{
// The queue of strings (NameList's base). Its destructor may throw: NameList's
// destructor 0x004DFAE0 destroys the fallback (+0xC) under an unwind state,
// then the list (the queues of pointers and integers call the primary
// template's out-of-line nothrow one).
template <> class ListQueue<ECBase::ECString> : public ECBase::ECList<ECBase::ECString>
{
  public:
    using std::list<ECBase::ECString>::front;
    __forceinline ~ListQueue() // inline in NameList's destructor
    {
    }
    ECBase::ECString PopFront(); // 0x00616E50

  protected:
    // the list head and the fallback copied in place: inline in
    // NameList::NameList 0x004DFA60
    __forceinline ListQueue(CopyFallback tag, const ECBase::ECString &value)
        : ECBase::ECList<ECBase::ECString>(tag, value)
    {
    }
};
} // namespace Core

namespace ECResMan
{
// A queue of resource names: CSAreaList::ReadAreas 0x006FC28E pops them with
// Core::ListQueue<ECString>::PopFront 0x00616E50 (ecx = the list); the
// constructor builds the list head and copies the fallback to +0xC.
class NameList : public Core::ListQueue<ECBase::ECString>
{
  public:
    NameList(ECBase::ECString fallback);          // 0x004DFA60
    ~NameList();                                  // 0x004DFAE0
    bool Contains(const ECBase::ECString &value); // 0x004E66D0
    void Splice(NameList *other);                 // 0x004E6A60
};
} // namespace ECResMan
