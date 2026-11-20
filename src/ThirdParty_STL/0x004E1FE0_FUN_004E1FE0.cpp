namespace std {
template<class T> class ctype;
template<> class ctype<char> {
public:
    char* vfunction2(char* first, char* last);
};
}

struct CtypeData { int pad0; void* table; };
int _Tolower(unsigned char value, void* table);

// FUNCTION: 0x004E1FE0
char* std::ctype<char>::vfunction2(char* first, char* last) {
    if (first != last) {
        do {
            *first = (char)_Tolower((unsigned char)*first, (char*)this + 8);
            ++first;
        } while (first != last);
    }
    return first;
}
