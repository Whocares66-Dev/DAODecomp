#include <math.h>
#include <xmmintrin.h>
// Complete the partial CDataArrays interface with the accessor from SubAction.h.
#define GetInteger(index) GetInteger(index); int GetFlag(unsigned int)
#include "Command.h"
#undef GetInteger

namespace std {
template<class T>
class list {
public:
    int unk0; int unk4; unsigned int count; int unkC;
    T* front();
    __forceinline bool empty() const { return count == 0; }
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual float PersonalSpace();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual int IsDead();
    int GetCurrentCommandType();
};

class CCParty {
public:
    int IsInParty(unsigned int id);
    int ForScript_GetFollowerState(unsigned int id);
};

class MovementPath;
class CCCreature : public CCObject {
public:
    virtual float PersonalSpace();
    virtual int IsDead();
    MovementPath* Movement();
    bool IsInCombat();
    CCParty* GetParty();
};

// Isolate the overlapping declarations while retaining the SubAction layout.
#define CDataArrays SubActionDataArrays
#define BlockRef SubActionBlockRef
#include <SubAction.h>
#undef BlockRef
#undef CDataArrays

class CurrentActionQueue {
public:
    Command* command;
    int unk4;
    SubAction* running;
    std::list<unsigned int> subActions;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

// Command.h exposes the four vector storage words.
__forceinline int PathSize(const std::vector<Vec3>* points)
{
    const Vec3* first = reinterpret_cast<const Vec3*>(points->pad[1]);
    const Vec3* last = reinterpret_cast<const Vec3*>(points->pad[2]);
    return first == 0 ? 0 : last - first;
}

class PartyFollow {
public:
    bool ShouldMove(CCCreature* follower, CCCreature* leader, int slot);
    bool LeaderPerceives(CCCreature* leader, CCCreature* follower);
    float slotLength[11];
};


// FUNCTION: 0x00760980
bool PartyFollow::ShouldMove(CCCreature* follower, CCCreature* leader, int slot)
{
    static float s_followSlack = 2.0f;
    char* f = (char*)follower;
    char* l = (char*)leader;
    // Keep the aligned geometry and the distance spill in a single local workspace.
    struct { Vec3f target; int pad[3]; float distance; Vec3f delta; } positions;
    Vec3f& target = positions.target;
    Vec3f& d = positions.delta;

    d.x = *(float*)(f + 0x120);
    d.y = *(float*)(f + 0x124);
    d.z = *(float*)(f + 0x128);
    target.x = *(float*)(l + 0x120);
    target.y = *(float*)(l + 0x124);
    target.z = *(float*)(l + 0x128);

    char* mv = (char*)((CCCreature*)leader)->Movement();
    if (mv != 0) {
        char* path = *(char**)(mv + 0x14);
        if (PathSize((std::vector<Vec3>*)(path + 0x70)) > 1) {
            if (*(unsigned char*)(l + 0xb24) == 0) {
                int st = *(int*)(l + 0xb20);
                if (st != 0 && st != 4) {
                    target.x = *(float*)(mv + 0x30);
                    target.y = *(float*)(mv + 0x34);
                    target.z = *(float*)(mv + 0x38);
                }
            }
        }
    }

    *(__m128*)&d = _mm_sub_ps(*(__m128*)&d, *(__m128*)&target);
    float zero = 0.0f;
    float sum = d.y * d.y + d.x * d.x + zero * zero;
    positions.distance = (float)sqrt(sum);

    float threshold = (follower->PersonalSpace() + this->slotLength[slot]) + s_followSlack;
    int lstate = *(int*)(l + 0xb20);
    if (lstate == 0 || lstate == 4) {
        threshold = (float)(threshold + 2.0);
    }
    if (positions.distance < threshold) {
        return false;
    }

    bool move = true;
    int cmd = ((CCObject*)follower)->GetCurrentCommandType();
    if (cmd == 0) {
        unsigned int* e = ((std::list<unsigned int>*)(f + 0x2cc))->front();
        if (*e != 0) {
            cmd = ((unsigned char*)*e)[2];
        }
    }
    if (((CCObject*)leader)->GetCurrentCommandType() == 0x26) {
        return false;
    }

    if (*(int*)(l + 0x254) != *(int*)(f + 0x254)) {
        move = false;
    } else if (((CCCreature*)leader)->GetParty()->IsInParty(((SmartData::Attribute*)(f + 4))->Get()) == 1
        && ((CCCreature*)leader)->GetParty()->ForScript_GetFollowerState(((SmartData::Attribute*)(f + 4))->Get()) != 1
        && ((CCCreature*)leader)->GetParty()->ForScript_GetFollowerState(((SmartData::Attribute*)(f + 4))->Get()) != 7) {
        move = false;
    } else if (follower->IsDead() != 0) {
        move = false;
    } else {
        int* p = *(int**)(f + 0xc60);
        if (p[0] != 0 || p[1] != -1) {
            move = false;
        } else if (cmd != 0) {
            if (cmd == 0x14) {
                CurrentActionQueue* rec = *(CurrentActionQueue**)(f + 0x2dc);
                if (!rec) goto decided;
                std::list<unsigned int>* actions = &rec->subActions;
                CDataArrays* arr;
                if (!actions->empty()) {
                    SubAction* sub = *reinterpret_cast<SubAction**>(actions->front());
                    arr = reinterpret_cast<CDataArrays*>(sub->data);
                    if (!arr) goto decided;
                } else {
                    Command* command = (Command*)*((std::list<unsigned int>*)(f + 0x2cc))->front();
                    if (!command) goto decided;
                    arr = command->data;
                    if (!arr) goto decided;
                }
                move = !arr->GetFlag(6);
            } else if (cmd != 0xe) {
                move = false;
            }
        }
    }
decided:
    if (!move && !((CCCreature*)leader)->IsInCombat()
        && !((CCCreature*)follower)->IsInCombat()
        && follower->IsDead() == 0
        && !LeaderPerceives(leader, follower)) {
        move = true;
    }
    return move;
}
