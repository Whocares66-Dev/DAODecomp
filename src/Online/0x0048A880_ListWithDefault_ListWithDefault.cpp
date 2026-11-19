namespace std {
template<class T> struct list {
    list() { head = _Buyheadnode(); size = 0; }
    static void* _Buyheadnode();
    void clear();
    int unk0;
    void* head;
    int size;
    ~list() { clear(); }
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
};
}

typedef std::pair<std::wstring, std::pair<std::list<std::wstring>, std::wstring> > ListDefault;

struct DefHolder {
    int a;
    void FUN_00483980();
};

class ListWithDefault {
public:
    ListWithDefault(ListDefault d);
    ~ListWithDefault();
    std::list<int> items;
    ListDefault def;
};

// FUNCTION: 0x0048A880
ListWithDefault::ListWithDefault(ListDefault d) : def(d)
{
}
