// Candidate for 0x0088FA20 InputModeGroup::operator=.

struct Iter { void* cont; void* node; };
namespace std {
template <class K, class V>
class _Tree {
public:
    void* erase(void* retIter, Iter first, Iter last);
    void* FUN_00460120(void* retIter, Iter first, Iter last);
};

template <class K, class V>
class map : public _Tree<K, V> {
public:
    void _Copy(const map& other);
    int unk0;
    void* head;
    unsigned size;
};

class wstring {
public:
    int pad[7];
    void operator=(const wstring& other);
};
}

class InputModeGroup {
public:
    struct Pair4 {
        std::map<unsigned int, unsigned int> m;
        int a;
        unsigned char b;
        __forceinline Pair4& operator=(const Pair4& o) {
            if (this != &o) {
                unsigned ret[2];
                void* h = m.head;
                Iter first = { &m, *(void**)h };
                Iter last = { &m, h };
                m.erase(ret, first, last);
                m._Copy(o.m);
                a = o.a;
                b = o.b;
            }
            return *this;
        }
    };
    struct Pair5 {
        std::map<std::wstring, bool> m;
        std::wstring s;
        unsigned char c;
        __forceinline Pair5& operator=(const Pair5& o) {
            if (this != &o) {
                unsigned ret[2];
                void* h = m.head;
                Iter first = { &m, *(void**)h };
                Iter last = { &m, h };
                m.FUN_00460120(ret, first, last);
                m._Copy(o.m);
                s = o.s;
                c = o.c;
            }
            return *this;
        }
    };
    unsigned char unk0;
    unsigned char unk1;
    Pair4 p1;
    Pair4 p2;
    unsigned char allowAllText;
    Pair5 p3;
    Pair5 p4;
    InputModeGroup& operator=(const InputModeGroup& other);
};

// FUNCTION: 0x0088FA20
InputModeGroup& InputModeGroup::operator=(const InputModeGroup& other)
{
    unk0 = other.unk0;
    unk1 = other.unk1;
    p1 = other.p1;
    p2 = other.p2;
    allowAllText = other.allowAllText;
    p3 = other.p3;
    p4 = other.p4;
    return *this;
}
