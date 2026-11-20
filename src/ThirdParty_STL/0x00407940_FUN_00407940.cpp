struct mbstate_t { unsigned int value; };
struct CtypeData { char pad[0x18]; int unk18; };
namespace std {
template<class T> class ctype;
template<> class ctype<wchar_t> {
public:
    CtypeData ctype_data;
    char vfunction14(wchar_t ch, char fallback);
};
}
int _Wcrtomb(char* out, wchar_t ch, mbstate_t* state, int* cvtvec);
extern unsigned int __security_cookie;
extern "C" void __fastcall __security_check_cookie(unsigned int cookie);

// FUNCTION: 0x00407940
char std::ctype<wchar_t>::vfunction14(wchar_t ch, char fallback) {
    mbstate_t state;
    char out[8];
    state.value = 0;
    int n = _Wcrtomb(out, ch, &state, &this->ctype_data.unk18);
    if (n != 1) return fallback;
    fallback = out[0];
    return fallback;
}
