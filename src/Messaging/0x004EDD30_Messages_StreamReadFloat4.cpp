namespace std {
template<class C> struct char_traits;
template<class C, class T> struct basic_istream {
    basic_istream& operator>>(float& value);
};
}

namespace Messages {
// FUNCTION: 0x004EDD30
void* StreamReadFloat4(void* stream, float* value)
{
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream;
    s->operator>>(value[0]);
    s->operator>>(value[1]);
    s->operator>>(value[2]);
    s->operator>>(value[3]);
    return stream;
}
}
