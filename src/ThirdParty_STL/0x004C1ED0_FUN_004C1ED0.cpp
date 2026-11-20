namespace std {
struct wstring {
    int pad0;
    wchar_t* buffer;
    int pad8[3];
    unsigned int length;
    unsigned int capacity;
    bool _Grow(unsigned int size, bool trim);
    void FUN_004C1ED0(unsigned int size);
};
}
// FUNCTION: 0x004C1ED0
void std::wstring::FUN_004C1ED0(unsigned int size) {
    unsigned int oldLength = length;
    if (oldLength <= size && capacity != size) {
        if (_Grow(size, true)) {
            length = oldLength;
            wchar_t* p = capacity >= 8 ? buffer : (wchar_t*)((char*)this + 4);
            p[oldLength] = 0;
        }
    }
}