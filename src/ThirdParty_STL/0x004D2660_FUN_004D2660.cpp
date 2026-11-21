#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<class C, class T, class A> class basic_stringstream;
typedef basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > wstringstream;
}

namespace ECBase {
struct ECString {
    std::wstring text;
    explicit ECString(const std::allocator<wchar_t>&) {}
    ECString(const ECString&);
    ECString* Assign(const wchar_t*);
};
}

namespace std {
template<class C, class T, class A> class basic_stringstream {
public:
    wstring str();
    ECBase::ECString FUN_004D2660();
};
}

// Copies the wide stream's contents into a newly constructed ECString.
// FUNCTION: 0x004D2660
template<> ECBase::ECString std::wstringstream::FUN_004D2660()
{

    // The original saves the address of the return object before constructing its text.
    ECBase::ECString result = ECBase::ECString(
        std::allocator<wchar_t>());

    result.Assign(str().c_str());
    return result;
}