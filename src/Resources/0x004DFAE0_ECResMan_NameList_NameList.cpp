// Candidate for 0x004DFAE0 ECResMan::NameList::~NameList.

namespace std {
class wstring {
public:
    ~wstring();
};
template<class A, class B>
struct pair {
    A first;
    B second;
};
template<class A, class B>
class list {
public:
    void clear();
    ~list() {
        clear();
        operator_delete(buf4);
        buf4 = 0;
    }
    int unk0;
    void* buf4;
};
}

void operator_delete(void* p);

namespace ECResMan {
class NameList {
public:
    std::list<unsigned int, std::wstring> items;
    int unk8;
    std::wstring name;
    ~NameList();
};
}

// FUNCTION: 0x004DFAE0
ECResMan::NameList::~NameList()
{
}
