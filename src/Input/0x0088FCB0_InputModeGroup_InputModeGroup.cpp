void __cdecl operator delete(void* p);

namespace std {
class wstring;
template <class K, class V>
class map {
public:
    ~map();
    int pad[0xb];
};

template <class K, class V>
class _Tree {
public:
    struct Iter { _Tree* owner; void* node; };
    Iter erase(Iter first, Iter last);
    int unk0;
    void* head;
    unsigned size;
    ~_Tree()
    {
        void* first = *(void**)head;
        Iter a = {this, first};
        Iter b = {this, head};
        erase(a, b);
        void* p = head;
        operator delete(p);
        head = 0;
        size = 0;
    }
};
}

class InputModeGroup {
public:
    char pad0[4];
    std::_Tree<unsigned int, unsigned int> tree4;
    char pad1[8];
    std::_Tree<unsigned int, unsigned int> tree18;
    char pad2[0xc];
    std::map<std::wstring, void*> map30;
    std::map<std::wstring, void*> map5c;
    ~InputModeGroup();
};

// FUNCTION: 0x0088FCB0
InputModeGroup::~InputModeGroup()
{
}



