// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Score 8: all 210 bytes match; checker incorrectly flags unnamed compiler-generated EH handler at 0x00A7A719 and EH function info at 0x00B9E660 for FUN_004C3AE0. Changing the function to an unsupported invented name makes checker say MATCH, so retained the required FUN name. Constructor, destructor, signedness and control-flow variations did not resolve reference errors.
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class string {
public:
    int pad;
    union { char buf[16]; char* ptr; } data;
    unsigned size_, cap_;
    string() { cap_ = 15; *(volatile unsigned*)&size_ = 0; data.buf[0] = 0; }
    ~string();
    void erase(unsigned, unsigned);
    void append(unsigned, char);
    void resize(unsigned n) { unsigned old = *(volatile unsigned*)&size_; if (n <= old) erase(n, -1); else append(n-old, 0); }
    char& operator[](unsigned i) { if (i > size_) _invalid_parameter_noinfo(); return (cap_ >= 16 ? data.ptr : data.buf)[i]; }
};
class wstring {
public:
    int pad;
    union { wchar_t buf[8]; wchar_t* ptr; } data;
    unsigned size_, cap_;
    string FUN_004C3AE0();
};
}
// Converts the wide string to a narrow string by copying its low bytes.
// FUNCTION: 0x004C3AE0
std::string std::wstring::FUN_004C3AE0() {
    std::string result;
    int n = size_;
    result.resize(n);
    const wchar_t* p = cap_ >= 8 ? data.ptr : data.buf;
    for (int i = 0; i < n; ++i) result[i] = (char)p[i];
    return result;
}



