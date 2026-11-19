namespace std {
template<class C> struct char_traits { };
template<class C> struct allocator { };
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
struct ios_base {
    int pad[0x22];
    ~ios_base();
};
template<class C, class T, class A> struct basic_stringstream : ios_base {
    basic_stringstream();
    ~basic_stringstream() {}
    void* ResetWideStringStream(std::wstring s);
};
}

class WideStringStream : public std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > {
public:
};

class GraphicsStructures {
public:
    void ReadMatrix4FromStream(void* stream, float* out);
    void ParseMatrix4Text(const std::wstring& text, float* out);
};

// FUNCTION: 0x005B44A0
void GraphicsStructures::ParseMatrix4Text(const std::wstring& text, float* out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    this->ReadMatrix4FromStream(&ss, out);
}
