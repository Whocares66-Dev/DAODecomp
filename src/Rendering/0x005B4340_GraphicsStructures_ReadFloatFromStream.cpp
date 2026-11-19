// Candidate for 0x005B4340 GraphicsStructures::ReadFloatFromStream.

namespace std {
template<class T> struct char_traits {};
template<class C, class T>
struct basic_istream {
    basic_istream& operator>>(float& value);
};
}

namespace GraphicsStructures {
void __stdcall ReadFloatFromStream(void* stream, float* out);
}

// FUNCTION: 0x005B4340
void __stdcall GraphicsStructures::ReadFloatFromStream(void* stream, float* out)
{
    ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream)->operator>>(*out);
}
