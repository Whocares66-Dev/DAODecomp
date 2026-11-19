namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
};
}

class WideStringStream {
public:
    WideStringStream();
    ~WideStringStream();
    void* ResetWideStringStream(std::wstring s);
    int pad[0x22];
};

class GraphicsStructures {
public:
    void ReadIntAndVector3FromStream(void* stream, void* out);
    void ParseIntAndVector3Text(const std::wstring& text, void* out);
};

// FUNCTION: 0x005B4720
void GraphicsStructures::ParseIntAndVector3Text(const std::wstring& text, void* out)
{
    WideStringStream ss;
    ss.ResetWideStringStream(text);
    ReadIntAndVector3FromStream(&ss, out);
}
