namespace std {
template<class C> struct char_traits { };
template<class C> struct allocator { };
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
private:
    int pad[7];
};
template<class C, class T, class A> struct basic_stringstream {
    int pad[0x22];
    basic_stringstream();
    ~basic_stringstream();
};
}

class WideStringStream {
public:
    void* ResetWideStringStream(std::wstring s);
};

class GraphicsStructures {
public:
    void ReadVector4FromStream(void* stream, float* out);
    void ParseVector4Text(const std::wstring& text, float* out);
};

// FUNCTION: 0x005B4400
void GraphicsStructures::ParseVector4Text(const std::wstring& text, float* out)
{
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
    ((WideStringStream*)&ss)->ResetWideStringStream(text);
    ReadVector4FromStream(&ss, out);
}
