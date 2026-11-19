namespace std {
template<class C> struct char_traits {};
template<class C, class T> struct basic_istream {};
basic_istream<wchar_t, char_traits<wchar_t> >& operator>>(basic_istream<wchar_t, char_traits<wchar_t> >& s, unsigned char& v);
}

namespace Messages {
class InputStringDataStream {
public:
    int unk0;
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > InputStringDataStream_data;
    void ReadByte(void* out);
};
}

// FUNCTION: 0x004EA430
namespace Messages {
void InputStringDataStream::ReadByte(void* out) {
    std::operator>>(InputStringDataStream_data, *(unsigned char*)out);
}
}
