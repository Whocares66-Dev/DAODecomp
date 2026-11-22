// best attempt, score 4 (0 = match), GPT-6.2 Astra (Codex): NAME: 0x0062ABC0 std::map<int,void*>::erase cannot be right because the matched callee takes a pointer to an ECList iterator/bool pair, erases its list node and returns another iterator/bool pair. Tick passes its running list at +0x10. All 324 bytes match, score 4 solely for the callee name at relocation +0xCA. Returning the pair by value, copying its members, reading it after Contains/delete and annotating list operations and the pair constructor noalias reproduced the original registers and stack slots.
namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L, class S, class O> class Attribute;
template<> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(float v);
    float Get() const;
    int unk4[3];
};
}

#include "CooldownEntry.h"

namespace std {
template<class A, class B> struct pair {
    __declspec(noalias) pair();
    A first;
    B second;
    __forceinline pair& operator=(const pair& rhs) {
        first = rhs.first;
        second = rhs.second;
        return *this;
    }
};
}

namespace ECBase {
template<class T> class ECList {
public:
    struct Node { Node* next; Node* prev; T value; };
    struct Position {
        const ECList* owner;
        Node* node;
        __forceinline Position& operator=(const Position& rhs) {
            owner = rhs.owner;
            node = rhs.node;
            return *this;
        }
    };
    typedef std::pair<Position, bool> Iterator;
    __declspec(noalias) T& GetFirst(Iterator& it);
    __declspec(noalias) T& GetNext_0xC(Iterator& it);
    __declspec(noalias) Iterator erase(Iterator* it);
    __declspec(noalias) bool Contains(const T& value) const;
    int unk0;
    Node* head;
    int unk8;
    T defaultValue;
};
}

void __cdecl _invalid_parameter_noinfo();
class CCCreatureStats;
typedef ECBase::ECList<CooldownEntry*> CooldownList;

class CooldownManager {
public:
    void Tick(float dt);
    CooldownList known;
    CooldownList running;
    CCCreatureStats* stats;
};

// FUNCTION: 0x0071C840
void CooldownManager::Tick(float dt)
{
    CooldownList::Iterator it;
    CooldownEntry* cur = running.GetFirst(it);
    bool more = it.second;
    CooldownEntry* entry = cur;
    while (more == true) {
        float remaining = cur->timeLeft.Get();
        remaining = remaining - dt > 0.0f ? remaining - dt : 0.0f;
        cur->timeLeft.SetValue(remaining);
        if (cur->duration > 0.0f)
            cur->fractionLeft.SetValue(remaining / cur->duration);
        else
            cur->fractionLeft.SetValue(0.0f);
        CooldownEntry** next;
        if (remaining > 0.0f) {
            next = &running.GetNext_0xC(it);
            more = it.second;
            entry = cur = *next;
            continue;
        } else {
            it = running.erase(&it);
            more = it.second;
            if (!known.Contains(entry)) {
                delete cur;
            }
            if (it.second) {
                if (!it.first.owner) _invalid_parameter_noinfo();
                if (it.first.node == it.first.owner->head) _invalid_parameter_noinfo();
                next = &it.first.node->value;
            } else {
                next = &running.defaultValue;
            }
        }
        cur = *next;
        entry = cur;
    }
}
