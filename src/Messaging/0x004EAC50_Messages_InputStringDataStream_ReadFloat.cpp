namespace std {
template<class C> struct char_traits {};
template<class C, class T> struct basic_istream {
    basic_istream& operator>>(float& value);
};
}

namespace Messages {
class InputStringDataStream {
public:
    virtual void ReadFloat(void* out);
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > InputStringDataStream_data;
};
}

// FUNCTION: 0x004EAC50
namespace Messages {
void InputStringDataStream::ReadFloat(void* out) {
    InputStringDataStream_data.operator>>(*(float*)out);
}
}
