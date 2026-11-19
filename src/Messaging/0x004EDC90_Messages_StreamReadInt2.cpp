namespace std {
template<class _Elem> struct char_traits { };
template<class _Elem, class _Traits> class basic_istream {
public:
    basic_istream<_Elem, _Traits>& operator>>(int& value);
};
}

namespace Messages {
// FUNCTION: 0x004EDC90
void* StreamReadInt2(std::basic_istream<wchar_t, std::char_traits<wchar_t> >* stream, int* value)
{
    stream->operator>>(*value);
    stream->operator>>(value[1]);
    return stream;
}
}
