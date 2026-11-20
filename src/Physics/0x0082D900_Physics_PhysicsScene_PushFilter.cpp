// best attempt, score 8 (0 = match), Claude Haiku 5.5: Bytes all match (0 differ, score 8 = only name flags). NAME: 0x00821520 Physics::GroupsMaskEquals cannot be right as a free function because every caller here sets ecx=this (mov ecx,esi) before the call with 2 stack args (stdcall-looking, ret 8); it is declared as member Physics::PhysicsScene::GroupsMaskEquals(void*, NxGroupsMask) and that reproduces the bytes. Also the second arg is the mask by value (pushed ebp). Remaining flags: 2 reference name warnings on that one callee.
namespace Multithreading {
class Mutex {
public:
    char pad0[0x20];
    bool Lock(int timeout);
    bool Unlock();
};

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

struct NxGroupsMask {
    unsigned int bits;
};

namespace std {
template<class T> class vector {
public:
    void push_back(T value);
    int pad[4];
};
template<> class vector<bool> {
public:
    void push_back(bool value);
    int pad[5];
};
}

namespace Physics {
class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class SceneContext {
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
    virtual void vf39();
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
    virtual void vf56(bool value);
    virtual void vf57(NxGroupsMask mask);
    virtual void vf58(NxGroupsMask mask);
    virtual void vf59();
    virtual bool vf60();
    virtual void* vf61(void* out);
    virtual void* vf62(void* out);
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
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
};

class PhysicsScene {
public:
    char pad0[4];
    Multithreading::Mutex mutex;          // +0x04
    SceneContext* unk24;                  // +0x24
    char pad1[0x144 - 0x28];
    std::vector<bool> unk144;             // +0x144
    std::vector<NxGroupsMask> unk158;     // +0x158
    std::vector<NxGroupsMask> unk168;     // +0x168
    void PushFilter(bool value, NxGroupsMask a, NxGroupsMask b);
    bool GroupsMaskEquals(void* a, NxGroupsMask b);
};
}

// FUNCTION: 0x0082D900
namespace Physics {
void PhysicsScene::PushFilter(bool value, NxGroupsMask a, NxGroupsMask b)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unk144.push_back(value);
    unk158.push_back(a);
    unk168.push_back(b);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    unk24->vf149();
    if (unk24->vf60() != value) {
        unk24->vf56(value);
    }
    int buf[4];
    bool diffA = !GroupsMaskEquals(unk24->vf61(buf), a);
    if (diffA) {
        unk24->vf57(a);
    }
    bool diffB = !GroupsMaskEquals(unk24->vf62(buf), b);
    if (diffB) {
        unk24->vf58(b);
    }
    unk24->vf150();
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}
}
