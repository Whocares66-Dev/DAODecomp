namespace std {
class wstring {
public:
    int pad[7];
};
struct iter { void* p; };
template<class A, class B>
class list {
public:
    int unk0;
    void* buf4;
    int unk8;
    iter end() { iter i; i.p = buf4; return i; }
    iter begin() { iter i; i.p = *(void**)buf4; return i; }
    void __stdcall _Splice(iter where, list& right, list& right2, iter first, list& right3, iter last, unsigned count, int z);
    void splice(iter where, list& right) {
        if (this != &right && right.unk8 != 0) {
            _Splice(where, right, right, right.begin(), right, right.end(), right.unk8, 0);
        }
    }
};
}

namespace ECResMan {
class NameList {
public:
    void Splice(NameList* other);
    std::list<unsigned int, std::wstring> items;
    std::wstring name;
};
}

// FUNCTION: 0x004E6A60
void ECResMan::NameList::Splice(ECResMan::NameList* other)
{
    items.splice(items.end(), other->items);
}
