struct It { void* p; void* c; };
struct Pair { It a; It b; };
struct Tag {};
namespace std {
class _Tree {
public:
    void* equal_range(Pair* result, void* key);
};
void __cdecl _Distance(It first, It last, unsigned int& count, Tag t);
}

class CCModule {
public:
    char pad0[0x178];
    std::_Tree disabledEvents;
    bool IsEventEnabled(unsigned int eventType);
};

// FUNCTION: 0x005FFE90
bool CCModule::IsEventEnabled(unsigned int eventType)
{
    Pair r;
    disabledEvents.equal_range(&r, &eventType);
    eventType = 0;
    Tag t;
    std::_Distance(r.a, r.b, eventType, t);
    return eventType == 0;
}
