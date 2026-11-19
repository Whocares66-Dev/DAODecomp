// Candidate for 0x005B4120 GraphicsStructures::ReadIntAndVector3FromStream. Check: python tools/daocheck.py <this file>

namespace std {
template<class C, class T>
class basic_istream {
public:
    basic_istream<C, T>* operator>>(unsigned int& value);
    basic_istream<C, T>* operator>>(float& value);
};
}

namespace GraphicsStructures {

// FUNCTION: 0x005B4120
void __stdcall ReadIntAndVector3FromStream(void* stream, void* out)
{
    std::basic_istream<wchar_t, int>* s = (std::basic_istream<wchar_t, int>*)stream;
    float* f = (float*)out;
    s->operator>>(*(unsigned int*)out);
    s->operator>>(f[1]);
    s->operator>>(f[2]);
    s->operator>>(f[3]);
}

}
