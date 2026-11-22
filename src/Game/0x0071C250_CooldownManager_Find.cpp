#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// List traversal state includes an extra word before the validity flag.
struct ListCursor {
    ListCursor();
    void* first;
    int unk;
    bool second;
};

namespace ECBase {

template<class T>
class ECList {
public:
    void** GetNext_0xC(void* iterator);
    int pad[4];
};
}

class CCCreatureStats;
struct CooldownEntry;

struct Stub {
    void** ListFrontOrDefault(void* pair);
};

class CooldownManager {
public:
    void* Find(int ability, void* tag);
    ECBase::ECList<void*> known;
    ECBase::ECList<void*> running;
    CCCreatureStats* stats;
};

// FUNCTION: 0x0071C250
void* CooldownManager::Find(int ability, void* tag)
{
    ListCursor r;
    int* node = (int*)*((Stub*)this)->ListFrontOrDefault(&r);
    ECBase::ECString* name = (ECBase::ECString*)tag;
    while (r.second == true) {
        if (node != 0 && node[0] == ability &&
            name->EqualsNoCase((ECBase::ECString*)(node + 1)))
            return node;
        node = (int*)*known.GetNext_0xC(&r);
    }
    node = (int*)*((Stub*)&running)->ListFrontOrDefault(&r);
    while (true) {
        if (r.second != true)
            return 0;
        if (node != 0 && node[0] == ability &&
            name->EqualsNoCase((ECBase::ECString*)(node + 1)))
            return node;
        node = (int*)*running.GetNext_0xC(&r);
    }
}
