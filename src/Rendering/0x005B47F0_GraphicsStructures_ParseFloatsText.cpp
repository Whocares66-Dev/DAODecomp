#include <windows.h>

namespace std {
template<class C> struct char_traits { };
template<class C> struct allocator { };

class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};

class ios_base {
public:
    ~ios_base();
};

template<class C, class T, class A> class basic_stringstream : public ios_base {
public:
    int pad[0x22];
    basic_stringstream();
};
}

class WideStringStream : public std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > {
public:
    void* ResetWideStringStream(std::wstring s);
};

class GraphicsStructures {
public:
    void ReadFloatsFromStream(void* stream, float* out, int count);
    void ParseFloatsText(const std::wstring& text, float* out, int count);
};

// FUNCTION: 0x005B47F0
void GraphicsStructures::ParseFloatsText(const std::wstring& text, float* out, int count)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadFloatsFromStream(&ss, out, count);
}
