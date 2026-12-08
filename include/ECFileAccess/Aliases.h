#pragma once
#include <stddef.h>
#include <utility>
#include "ECBase/ECString.h"

namespace ECFileAccess
{
// One alias: name, path, next node (a singly linked list; Clear/Add/Remove walk
// it).
struct AliasNode
{
    struct Entry
    {
        __forceinline Entry()
        {
        }
        ECBase::ECString first;
        ECBase::ECString second;
    };
    // The default constructor folds with the pair constructor at 0x005B6E30.
    __declspec(noinline) AliasNode()
    {
    }
    Entry entry;     // +0x0
    AliasNode *next; // +0x38
};

// sizeof 4: the list head (EngineServices holds a pointer to it at +0x18).
class Aliases
{
  public:
    Aliases();                                                  // 0x00451780 (folded with Stub::ClearDword_0x0)
    ~Aliases();                                                 // 0x004CA610
    static Aliases *Get();                                      // 0x004C0010
    bool Add(ECBase::ECString *name, ECBase::ECString *path);                           // 0x004CA620
    void Clear();                                               // 0x004CA590
    const ECBase::ECString &Find(const ECBase::ECString &name); // 0x004CA8D0
    ECBase::ECString Path(const ECBase::ECString &name);        // 0x004CA780
    ECBase::ECString GetExtensionForType(const int &type);         // 0x004C9E30
    bool Remove(ECBase::ECString *name);                                    // 0x004CA710
    // 0x004CA910: whether the name has a three-letter extension (a '.' four
    // characters from the end); __thiscall on Aliases::Get()'s result, the body
    // never reads ecx (CCItem::LoadTemplate 0x00755820, CResGFF::CResGFF 0x00A37AB0);
    // it sets all of eax, both callers test only al
    int HasExtensionOfThree(const ECBase::ECString *name);

    AliasNode *head; // +0x0
};
} // namespace ECFileAccess

// The path an alias names.
__forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}
