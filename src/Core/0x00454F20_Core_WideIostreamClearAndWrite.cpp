namespace std {
class ios_base {
public:
    void clear(int state, bool reraise);
};
class wostream {
};
wostream& __cdecl operator<<(wostream& os, const wchar_t* text);
}

namespace Core {
class WideIostream {
public:
    void* WideIostreamClearAndWrite(wchar_t* text);
};
}

// FUNCTION: 0x00454F20
void* Core::WideIostream::WideIostreamClearAndWrite(wchar_t* text)
{
    int* vtbl = *(int**)this;
    char* ios = (char*)this + vtbl[1];
    int flags;
    if (*(int*)(ios + 0x28)) {
        flags = 0;
    } else {
        flags = 4;
    }
    ((std::ios_base*)ios)->clear(flags, false);
    std::operator<<(*(std::wostream*)((char*)this + 8), text);
    return this;
}
