// Candidate for 0x007DECB0 EC::Cutscene::ActorMember168Core::~ActorMember168Core.

namespace ECMemory {
void operator_delete(void* p);
}

struct Elem;

namespace std {
template <class T>
struct list {
    void* unk0;
    void* head;
    void clear();
};
}

namespace EC {
namespace Cutscene {
struct ListHolder {
    std::list<Elem> lst;
    __forceinline void Release() {
        lst.clear();
        ECMemory::operator_delete(lst.head);
        lst.head = 0;
    }
};

class ActorMember168Core {
public:
    int unk0;
    ListHolder unk4;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    ~ActorMember168Core();
};
}
}

// FUNCTION: 0x007DECB0
EC::Cutscene::ActorMember168Core::~ActorMember168Core()
{
    if (unk14 != 0) {
        ECMemory::operator_delete(unk14);
    }
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk4.Release();
}
