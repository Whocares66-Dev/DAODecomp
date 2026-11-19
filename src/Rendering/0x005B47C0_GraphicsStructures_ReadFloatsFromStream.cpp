// Candidate for 0x005B47C0 GraphicsStructures::ReadFloatsFromStream.

namespace std {
template<class C> struct char_traits { };
template<class C, class T> class basic_istream {
public:
    void* operator>>(float* value);
};
}

class GraphicsStructures {
public:
    static void __stdcall ReadFloatsFromStream(void* stream, int count, float* out);
};

// FUNCTION: 0x005B47C0
void __stdcall GraphicsStructures::ReadFloatsFromStream(void* stream, int count, float* out)
{
    int n = count;
    if (n > 0) {
        std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream;
        float* p = out;
        do {
            s->operator>>(p);
            p += 1;
        } while (--n != 0);
    }
}
