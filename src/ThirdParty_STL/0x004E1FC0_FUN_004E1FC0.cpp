struct _Ctypevec;
int __cdecl _Tolower(unsigned char value, _Ctypevec* table);

namespace std {
template<class C> class ctype;
template<> class ctype<char> {
public:
    void vfunction3(volatile unsigned char value);
};
}

// FUNCTION: 0x004E1FC0
void std::ctype<char>::vfunction3(volatile unsigned char value) {
    _Tolower(value, reinterpret_cast<_Ctypevec*>(reinterpret_cast<char*>(this) + 8));
}
