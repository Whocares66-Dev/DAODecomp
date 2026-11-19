// Candidate for 0x005B40E0 GraphicsStructures::ReadMatrix4FromStream.

namespace std {
template<class C, class T> struct basic_istream {
    bool FUN_004D29D0();
    basic_istream& operator>>(float& value);
};
template<class C> struct char_traits { };
}

class GraphicsStructures {
public:
    static void __stdcall ReadMatrix4FromStream(void* stream, float* out);
};

// FUNCTION: 0x005B40E0
void __stdcall GraphicsStructures::ReadMatrix4FromStream(void* stream, float* out)
{
    std::basic_istream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)stream;
    float* p = out;
    int i = 0;
    do {
        if (s->FUN_004D29D0()) {
            return;
        }
        (*s >> *p);
        ++i;
        ++p;
    } while (i < 0x10);
}
