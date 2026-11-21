// Candidate for 0x0071C660 CooldownManager::CooldownManager.

namespace Core {
template<class T>
class ListQueue {
public:
    ListQueue(int);
    ~ListQueue();
    int pad[4];
};
}

class CCCreatureStats;
struct CooldownEntry;

class CooldownManager {
public:
    CooldownManager(CCCreatureStats* s);
    Core::ListQueue<CooldownEntry*> known;
    Core::ListQueue<CooldownEntry*> running;
    CCCreatureStats* stats;
};

// FUNCTION: 0x0071C660
CooldownManager::CooldownManager(CCCreatureStats* s)
    : known(0), running(0), stats(s)
{
}

