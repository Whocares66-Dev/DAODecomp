// Candidate for 0x004EAC10 Messages::InputStringDataStream::ReadInt16. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class C> struct char_traits {};
template<class C, class T> struct basic_istream {
    basic_istream& operator>>(short& v);
};
}

namespace Messages {
class InputStringDataStream {
public:
    int unk0;
    std::basic_istream<wchar_t, std::char_traits<wchar_t> > stream;
    void ReadInt16(short* out);
};
}

// FUNCTION: 0x004EAC10
void Messages::InputStringDataStream::ReadInt16(short* out)
{
    stream >> *out;
}
