namespace std {
template<class C> struct char_traits { };
template<class C, class T> class basic_istream {
public:
    char FUN_004D29D0();
    void* operator>>(float& value);
};
}

class GraphicsStructures {
public:
    static void __stdcall ReadVector4FromStream(void* stream, float* out);
};

// FUNCTION: 0x005B40A0
void __stdcall GraphicsStructures::ReadVector4FromStream(void* stream, float* out)
{
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s =
        (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream;
    float* p = out;
    int i = 0;
    do {
        if (s->FUN_004D29D0() != 0) {
            return;
        }
        s->operator>>(*p);
        i = i + 1;
        p = p + 1;
    } while (i < 4);
}
