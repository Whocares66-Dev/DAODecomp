namespace std {
template<class C, class T, class A> struct basic_stringstream {
    int pad[0x22];
    basic_stringstream();
    ~basic_stringstream();
};
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

// Free function; the original passes the stream in ecx and the wstring on the stack (ret 0x1c).
void* __fastcall ResetWideStringStream(void* stream, std::wstring s);

class GraphicsStructures {
public:
    void ParseFloatListText(const std::wstring& text, void* floatVector);
    void ReadFloatListFromStream(void* stream, void* floatVector);
};

// FUNCTION: 0x005B4680
void GraphicsStructures::ParseFloatListText(const std::wstring& text, void* floatVector)
{
    std::basic_stringstream<wchar_t, int, int> ss;
    ResetWideStringStream(&ss, text);
    ReadFloatListFromStream(&ss, floatVector);
}
