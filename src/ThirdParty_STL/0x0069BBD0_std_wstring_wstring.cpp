#include <string>

// Preserve the two calls visible in the executable's constructor chain.
extern template std::wstring& std::basic_string<wchar_t>::assign(
    const std::wstring&, unsigned, unsigned);
template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::wstring&);

// The VM uses this constructor when copying a resource array element (tag 0x60).
// ECString is a known std::wstring-derived type with this layout. The callers
// establish the resource value's size and copying behavior, but omit its type name.
namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const ECString& other);
};
}

// FUNCTION: 0x0069BBD0
ECBase::ECString::ECString(const ECString& other)
    : std::wstring(other)
{
}
