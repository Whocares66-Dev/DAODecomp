struct _Ctypevec { char bytes[1]; };
int _Toupper(unsigned int, _Ctypevec*);
namespace std {
template<class C> struct ctype;
template<> struct ctype<char> {
    char pad[8];
    _Ctypevec data;
    char* vfunction4(char*, char*);
};
// FUNCTION: 0x004E2030
char* ctype<char>::vfunction4(char* first, char* last) {
    if (first != last) {
        do {
            *first = (char)::_Toupper((unsigned char)*first, &data);
            ++first;
        } while (first != last);
    }
    return first;
}
}
