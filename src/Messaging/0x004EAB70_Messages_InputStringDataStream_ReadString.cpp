namespace std {
template<class C> struct char_traits {};
template<class C, class T> struct basic_istream {
    void* getline(wchar_t* buffer, int count, wchar_t delim);
    void unget();
};
basic_istream<wchar_t, char_traits<wchar_t> >& operator>>(basic_istream<wchar_t, char_traits<wchar_t> >& s, wchar_t& v);
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
    void FUN_004C4BE0(void* stream);
};
}

namespace Messages {
class InputStringDataStream {
public:
    int unk0;
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > InputStringDataStream_data;
    void ReadString(void* out);
};
}

// FUNCTION: 0x004EAB70
namespace Messages {
void InputStringDataStream::ReadString(void* out) {
    wchar_t c = 0;
    std::operator>>(InputStringDataStream_data, c);
    if (c == 0x22) {
        wchar_t buf[256];
        InputStringDataStream_data.getline(buf, 0x100, 0x22);
        ((ECBase::ECString*)out)->Assign(buf);
    } else {
        InputStringDataStream_data.unget();
        ((ECBase::ECString*)out)->FUN_004C4BE0(&InputStringDataStream_data);
    }
}
}
