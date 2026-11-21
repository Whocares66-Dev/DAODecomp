#include <wchar.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    int allocator;
    union { wchar_t buf[8]; wchar_t* ptr; } data;
    unsigned size_, cap_;
    wstring() throw();
    ~wstring() throw();
    __forceinline const wchar_t* ptr() const { if (cap_ >= 8) return data.ptr; return data.buf; }
    wchar_t& operator[](unsigned i) const { if (i > size_) _invalid_parameter_noinfo(); return (wchar_t&)ptr()[i]; }
};
}
namespace ECBase { class ECString { public: std::wstring text; ECString* Assign(const wchar_t*); ECString FUN_004C3BC0(); }; }
// Filters a wide string to alphanumeric characters and underscores.
// FUNCTION: 0x004C3BC0
ECBase::ECString ECBase::ECString::FUN_004C3BC0() {
    ECString result;
    wchar_t buf[64];
    unsigned n = text.size_;
    int j = 0;
    for (unsigned i = 0; i < n; ++i) {
        if (iswalnum(text[i]) || text[i] == L'_') {
            buf[j++] = text[i];
            if (j > 62) break;
        }
    }
    buf[j] = 0;
    result.Assign(buf);
    return result;
}


