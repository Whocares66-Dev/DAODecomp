// Candidate for 0x004EAC00 Messages::InputStringDataStream::ReadBool. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class C> struct char_traits {};
template<class C, class T> struct basic_istream {
    basic_istream& operator>>(bool& value);
};
}

namespace Messages {
class InputStringDataStream {
public:
    virtual void ReadBool(void* out);
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > InputStringDataStream_data;
};
}

// FUNCTION: 0x004EAC00
namespace Messages {
void InputStringDataStream::ReadBool(void* out) {
    InputStringDataStream_data.operator>>(*(bool*)out);
}
}
