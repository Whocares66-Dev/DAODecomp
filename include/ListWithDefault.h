#pragma once

namespace ECMemory { void operator_delete(void* p); }
namespace std {
template<class T> struct list {
    list() { head = _Buyheadnode(); size = 0; }
    static void* _Buyheadnode();
    void clear();
    int unk0;
    void* head;
    int size;
    ~list() { clear(); ECMemory::operator_delete(head); head = 0; }
};
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class K, class V> struct pair {
    K first;
    V second;
    pair(const pair& o);
    ~pair();
    void FUN_00483980();
};
}
typedef std::pair<std::wstring, std::pair<std::list<std::wstring>, std::wstring> > ListDefault;
class ListWithDefault {
public:
    ListWithDefault(ListDefault d);
    ~ListWithDefault();
    std::list<int> items;
    ListDefault def;
};
