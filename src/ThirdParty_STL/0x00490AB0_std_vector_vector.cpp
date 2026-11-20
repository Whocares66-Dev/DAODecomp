// Candidate for 0x00490AB0 std::vector<OnlineRec24>::vector. Check: python tools/daocheck.py <this file>
// Stand-in STL (the game's std::wstring is 0x1c bytes, which the real VC8 headers do not match).

namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};

class allocator_base {
public:
    ~allocator_base();
};

template<class T> struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    allocator_base _Alval;
    vector(unsigned int count) : _Myfirst(0), _Mylast(0), _Myend(0), _Alval() {
        if (count > 0) resize(count, T());
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}

struct OnlineRec24 {
    int a;
    int b;
    std::wstring text;
};

// FUNCTION: 0x00490AB0 std::vector<OnlineRec24>::vector
template class std::vector<OnlineRec24>;
