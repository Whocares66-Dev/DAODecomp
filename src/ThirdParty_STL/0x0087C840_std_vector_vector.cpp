// best attempt, score 4 (0 = match), Claude Sonnet (subscription): 0 bytes differ, score 4 (name only). NAME: 0x004C2480 std::wstring::wstring cannot be right because std::wstring is a typedef of basic_string<wchar_t>; the checker names the declared callee std::basic_string<>::basic_string (or ECBase::ECString::ECString, as the matched 0x004C2480 file does) and rejects both. Stand-in std::vector with a leading base (int + zeroing ctor + dtor), _Construct_n(n, T v) by value; Entry { int unk0[2]; std::wstring name; int unk24; Entry() : unk0(), name(L"") {} }.
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const wchar_t*); }
namespace InputMapper { struct Entry { int unk0[2]; std::wstring name; int unk24; Entry() : unk0(), name(L"") {} }; }
namespace std {
struct _Vector_base { int unk0; void* _Myfirst; void* _Mylast; void* _Myend; _Vector_base() : _Myfirst(0), _Mylast(0), _Myend(0) {} ~_Vector_base(); };
template<class T> struct vector : _Vector_base {
    void _Construct_n(unsigned int n, T v);
    vector(unsigned int n);
    ~vector();
};
}
// FUNCTION: 0x0087C840 std::vector<InputMapper::Entry>::vector
template<class T> std::vector<T>::vector(unsigned int n) { if (n > 0) _Construct_n(n, T()); }
void FUN_0087C840(unsigned int n) { std::vector<InputMapper::Entry> v(n); }
