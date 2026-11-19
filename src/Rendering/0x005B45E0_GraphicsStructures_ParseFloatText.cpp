namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class WideStringStream {
public:
    int pad0[0x22];
    WideStringStream();
    ~WideStringStream();
};

// the stream is passed in ecx, the wstring by value on the stack (ret 0x1c)
void* __fastcall ResetWideStringStream(WideStringStream* self, std::wstring s);

class GraphicsStructures {
public:
    void ReadFloatFromStream(void* stream, float* out);
    void ParseFloatText(const std::wstring& text, float* out);
};

// FUNCTION: 0x005B45E0
void GraphicsStructures::ParseFloatText(const std::wstring& text, float* out)
{
    WideStringStream ss;
    ResetWideStringStream(&ss, std::wstring(text));
    ReadFloatFromStream(&ss, out);
}
