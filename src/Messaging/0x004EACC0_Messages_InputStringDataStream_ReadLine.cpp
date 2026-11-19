namespace std {
template<class C> struct char_traits {};
template<class C, class T> struct basic_istream {
    void getline(wchar_t* buffer, int count, wchar_t delim);
};
}

struct BasicIosStub {
    wchar_t FUN_00409CC0(int c);
};

extern unsigned int __security_cookie;
void __fastcall __security_check_cookie(unsigned int cookie);
namespace ECBase {
struct ECString {
    void Assign(const wchar_t* s);
};
}

namespace Messages {
class InputStringDataStream {
public:
    int unk0;
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > InputStringDataStream_data;
    void ReadLine(void* out);
};
}

// FUNCTION: 0x004EACC0
namespace Messages {
void InputStringDataStream::ReadLine(void* out) {
    wchar_t buf[256];
    ECBase::ECString* dst = (ECBase::ECString*)out;
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s = &InputStringDataStream_data;
    s->getline(buf, 0x100, ((BasicIosStub*)((char*)s + *(int*)(*(int*)s + 4)))->FUN_00409CC0(10));
    dst->Assign(buf);
}
}
