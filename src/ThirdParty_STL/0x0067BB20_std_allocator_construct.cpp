#include <memory>
#include <utility>
#include <new>

// The game's std::wstring: its copy constructor is an out-of-line function (0x004C2510),
// so a stand-in with the copy constructor declared, not defined (as in other matched files).
namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};

template<> class allocator<pair<wstring, int> > {
public:
    typedef pair<wstring, int> value_type;
    typedef pair<wstring, int>* pointer;
    // Placement-constructs a copy of v at p (null-checked, with the pair's EH frame).
    static void __cdecl construct(pointer p, const value_type& v);
};
}

// FUNCTION: 0x0067BB20 std::allocator<std::pair<std::wstring,int> >::construct
void __cdecl std::allocator<std::pair<std::wstring, int> >::construct(pointer p, const value_type& v) {
    void* vp = p;
    ::new (vp) value_type(v);
}
