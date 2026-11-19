// Candidate for 0x0071C660 CooldownManager::CooldownManager.

namespace std {
template<class T>
class list {
public:
    list(int);
    ~list();
    int pad[4];
};
}

class CCCreatureStats;
struct CooldownEntry;

class CooldownManager {
public:
    CooldownManager(CCCreatureStats* s);
    std::list<CooldownEntry*> known;
    std::list<CooldownEntry*> running;
    CCCreatureStats* stats;
};

// FUNCTION: 0x0071C660
CooldownManager::CooldownManager(CCCreatureStats* s)
    : known(0), running(0), stats(s)
{
}
