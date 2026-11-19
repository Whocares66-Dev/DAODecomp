// Candidate for 0x004DFA60 ECResMan::NameList::NameList.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class A, class B>
class list {
public:
    list() {
        buf4 = _Buyheadnode();
        unk8 = 0;
    }
    static void* _Buyheadnode();
    void clear();
    ~list() {
        clear();
        operator_delete(buf4);
        buf4 = 0;
    }
    int unk0;
    void* buf4;
    int unk8;
};
}

void operator_delete(void* p);

namespace ECResMan {
class NameList {
public:
    NameList(std::wstring n);
    std::list<unsigned int, std::wstring> items;
    std::wstring name;
    ~NameList();
};
}

// FUNCTION: 0x004DFA60
ECResMan::NameList::NameList(std::wstring n)
    : items(), name(n)
{
}
