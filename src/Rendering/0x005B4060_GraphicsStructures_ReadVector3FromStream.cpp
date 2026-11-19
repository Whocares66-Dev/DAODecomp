namespace std {
template<class C> struct char_traits {};
template<class C, class T> class basic_istream {
public:
    char FUN_004D29D0();
    basic_istream& operator>>(float& value);
};
}

class GraphicsStructures {
public:
    static void __stdcall ReadVector3FromStream(void* stream, float* out);
};

// FUNCTION: 0x005B4060
void __stdcall GraphicsStructures::ReadVector3FromStream(void* stream, float* out)
{
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s =
        (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream;
    int i = 0;
    float* v = out;
    do {
        if (s->FUN_004D29D0())
            break;
        s->operator>>(*v);
        i = i + 1;
        v = v + 1;
    } while (i < 3);
    out[3] = 0.0f;
}
