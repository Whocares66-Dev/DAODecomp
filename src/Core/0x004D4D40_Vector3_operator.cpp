// Candidate for 0x004D4D40 Vector3::operator<<. Check: python tools/daocheck.py <this file>

class Vector3 {
public:
    float x;
    float y;
    float z;
};

namespace std {
template<class C, class T> class basic_ostream {
public:
    basic_ostream<C, T>& operator<<(float v);
};
template<class C, class T> basic_ostream<C, T>& operator<<(basic_ostream<C, T>& os, const C* text);
}

extern const wchar_t DAT_00af0ca0[];
extern const wchar_t DAT_00af0ca4[];
extern const wchar_t DAT_00af0c94[];

// FUNCTION: 0x004D4D40
void* __cdecl operator<<(void* stream, Vector3& vec)
{
    void* p = stream ? (char*)stream + 8 : 0;
    std::operator<<(*(std::basic_ostream<wchar_t, int>*)p, DAT_00af0ca0);
    float* v = &vec.x;
    void* esi = (char*)stream + 8;
    std::operator<<(((std::basic_ostream<wchar_t, int>*)esi)->operator<<(v[0]), DAT_00af0ca4);
    std::operator<<(((std::basic_ostream<wchar_t, int>*)esi)->operator<<(v[1]), DAT_00af0ca4);
    ((std::basic_ostream<wchar_t, int>*)esi)->operator<<(v[2]);
    std::operator<<(*(std::basic_ostream<wchar_t, int>*)(stream ? esi : 0), DAT_00af0c94);
    return stream;
}
