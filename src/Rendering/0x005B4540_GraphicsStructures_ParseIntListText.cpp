namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
template<class C, class T, class A>
struct basic_stringstream {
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
    void ReadIntListFromStream(void* stream, void* intVector);
    void ParseIntListText(void* text, void* intVector);
};

// FUNCTION: 0x005B4540
void GraphicsStructures::ParseIntListText(void* text, void* intVector)
{
    std::basic_stringstream<wchar_t, int, int> ss;
    WideStringStream* ops = (WideStringStream*)&ss;
    ops->ResetWideStringStream(*(std::wstring*)text);
    this->ReadIntListFromStream(&ss, intVector);
}
