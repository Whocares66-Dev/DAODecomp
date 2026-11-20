// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer& other);
    int unk0;
    int unk4;
};
}

struct Guard {
    Guard() {}
    ~Guard();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void FUN_004FDDA0(unsigned int count, Multithreading::SynchSafePointer<int> guard);
    int pad0;
    int unk4;
    int unk8;
    int unkC;
    Guard unk10;
};
}

// FUNCTION: 0x004FC640
ECBase::ECDynArray<int>::ECDynArray(unsigned int count)
    : unk4(0), unk8(0), unkC(0)
{
    if (count > 0) {
        FUN_004FDDA0(count, Multithreading::SynchSafePointer<int>(0));
    }
}
