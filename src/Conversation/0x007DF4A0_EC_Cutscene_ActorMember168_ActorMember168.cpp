namespace ECMemory {
void operator_delete(void* p);
}

struct Elem36;

namespace std {
template<class T> struct less {  };
template<class T> struct allocator {};
template <class T>
struct list {
    void* unk0;
    void* head;
    int size;
    void* _Buynode();
    void clear();
    list() {
        head = _Buynode();
        size = 0;
    }
    ~list();
};
}

#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
template<class T>
struct SynchSafePointer {
    T* target;
    unsigned char weak;
    void CopyFrom(const SynchSafePointer& o);
    SynchSafePointer(const SynchSafePointer& o) { CopyFrom(o); }
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace EC {
namespace Cutscene {

struct ListCursor {
    void* list;
    void* node;
};

__forceinline ListCursor MakeCursor(std::list<Elem36>* l) {
    ListCursor r;
    r.node = l->head;
    r.list = l;
    return r;
}

struct Member10 {
    int pad[4];
    void FUN_006AFE40(int n, ListCursor* p);
};

class ActorMember168Core {
public:
    ActorMember168Core(const std::less<int>& a, const std::allocator<int>& b);
    ~ActorMember168Core();
    int unk0;
    std::list<Elem36> unk4;
    Member10 unk10;
    int unk20;
    int unk24;

};

class ActorMember168 : public ActorMember168Core {
public:
    ActorMember168(Multithreading::SynchSafePointer<int> a);
    std::wstring name;                                  // +0x28
    Multithreading::SynchSafePointer<int> ptr;          // +0x44
};

EC::Cutscene::ActorMember168Core::ActorMember168Core(const std::less<int>& a, const std::allocator<int>& b)
{
    ListCursor c = MakeCursor(&unk4);
    unk10.FUN_006AFE40(9, &c);
    unk20 = 1;
    unk24 = 1;
}

// FUNCTION: 0x007DF4A0
ActorMember168::ActorMember168(Multithreading::SynchSafePointer<int> a)
    : ActorMember168Core(std::less<int>(), std::allocator<int>()), ptr(a)
{
}

}
}


