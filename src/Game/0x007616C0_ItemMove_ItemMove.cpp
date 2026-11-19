namespace std {
template<class T> struct vector {
    void* storage[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct wstring {
    wchar_t* ptr;
    int len;
    int cap;
    ~wstring();
};
}

class ItemMove {
public:
    int success;
    int pad4[6];
    void* item;
    std::vector<void*> displaced;
    int pad30[4];
    std::wstring wtext;
    ~ItemMove();
};

// FUNCTION: 0x007616C0
ItemMove::~ItemMove() {}
