namespace std {
template<class C> struct char_traits {};
template<class C, class T> struct basic_istream {
};
template<class C, class T> basic_istream<C, T>& operator>>(basic_istream<C, T>& stream, wchar_t& c);
}

namespace Messages {
class InputStringDataStream {
public:
    virtual void ReadWChar(void* out);
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > InputStringDataStream_data;
};
}

// FUNCTION: 0x004EA9E0
namespace Messages {
void InputStringDataStream::ReadWChar(void* out) {
    std::operator>>(InputStringDataStream_data, *(wchar_t*)out);
}
}
