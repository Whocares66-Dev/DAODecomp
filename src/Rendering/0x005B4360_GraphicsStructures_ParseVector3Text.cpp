namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
class ios_base {
public:
    int pad[0x22];
    ~ios_base();
};
}

class WideStringStream : public std::ios_base {
public:
    WideStringStream();
};

void* __fastcall ResetWideStringStream(void* stream, std::wstring s);

class GraphicsStructures {
public:
    void ReadVector3FromStream(void* stream, float* out);
    void ParseVector3Text(const std::wstring& text, float* out);
};

// FUNCTION: 0x005B4360
void GraphicsStructures::ParseVector3Text(const std::wstring& text, float* out)
{
    WideStringStream ss;
    ResetWideStringStream(&ss, text);
    this->ReadVector3FromStream(&ss, out);
}
