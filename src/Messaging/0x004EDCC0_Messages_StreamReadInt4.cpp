namespace std {
template<class C, class T> class basic_istream {
public:
    basic_istream<C, T>& operator>>(int& value);
};
template<class C> struct char_traits { };
}

namespace Messages {
// FUNCTION: 0x004EDCC0
void* StreamReadInt4(std::basic_istream<wchar_t, std::char_traits<wchar_t> >* stream, int* values)
{
    stream->operator>>(values[0]);
    stream->operator>>(values[1]);
    stream->operator>>(values[2]);
    stream->operator>>(values[3]);
    return stream;
}
}
