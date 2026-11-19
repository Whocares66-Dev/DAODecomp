// Candidate for 0x004EAC20 Messages::InputStringDataStream::ReadUInt16. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct char_traits {};
template<class C, class T>
struct basic_istream {
    basic_istream& operator>>(unsigned short& v);
};
}

namespace Messages {
class InputStringDataStream {
public:
    int unk0;
    std::basic_istream<wchar_t, std::char_traits> data;
    void ReadUInt16(unsigned short& out);
};
}

// FUNCTION: 0x004EAC20
void Messages::InputStringDataStream::ReadUInt16(unsigned short& out)
{
    data >> out;
}
