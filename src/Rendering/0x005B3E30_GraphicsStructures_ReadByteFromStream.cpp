// Candidate for 0x005B3E30 GraphicsStructures::ReadByteFromStream. Check: python tools/daocheck.py <this file>

namespace std {
    template<class C> struct char_traits {};
    template<class C, class T> struct basic_istream { };
    basic_istream<wchar_t, char_traits<wchar_t> >& operator>>(basic_istream<wchar_t, char_traits<wchar_t> >& stream, unsigned char& out);
}

namespace GraphicsStructures {
    void* __stdcall ReadByteFromStream(std::basic_istream<wchar_t, std::char_traits<wchar_t> >& stream, unsigned char& out);
}

// FUNCTION: 0x005B3E30
void* __stdcall GraphicsStructures::ReadByteFromStream(std::basic_istream<wchar_t, std::char_traits<wchar_t> >& stream, unsigned char& out)
{
    return &std::operator>>(stream, out);
}
