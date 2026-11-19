// Candidate for 0x00473570 Renderer::SQProgramBuilderXML2::ParseSelect.

namespace std {
struct wstring {
    int words[7];
    wstring& operator=(const wchar_t* s);
};
template<class T> struct list {
    void push_back(const T& v);
};
}

extern wchar_t g_emptyString[];
wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    void ParseSelect();
    void SelectStage(unsigned short* name);
private:
    char pad0[0x14];
    std::list<int> items;   // +0x14
    char pad1[0x24 - 0x14 - sizeof(std::list<int>)];
    std::wstring text;      // +0x24
    int unk40;              // +0x40
};

}

// FUNCTION: 0x00473570
void Renderer::SQProgramBuilderXML2::ParseSelect()
{
    wchar_t* name = wcstok(0, L" \t");
    if (name == 0) {
        items.push_back(3);
        unk40 = 1;
    }
    SelectStage((unsigned short*)name);
    text = g_emptyString;
}
