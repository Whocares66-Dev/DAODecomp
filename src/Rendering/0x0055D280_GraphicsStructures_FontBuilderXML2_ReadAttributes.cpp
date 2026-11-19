namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder();
    virtual void StartElement(unsigned short* name, unsigned short** attrs) = 0;
    virtual void EndElement(unsigned short* name) = 0;
    virtual void CharacterData(const wchar_t* text, int count) = 0;
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
int __cdecl _wtoi(const wchar_t* s);

struct ElementSink {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void SetSpacing(int value);
};

namespace GraphicsStructures {
class FontBuilderXML2 : public XMLParser2::IBuilder {
public:
    FontBuilderXML2(void* parserFactory, void* sink);
    virtual void ReadAttributes(const wchar_t** attrs);
    virtual void* TakeResult();
    virtual ~FontBuilderXML2();
    virtual void StartElement(unsigned short* name, unsigned short** attrs);
    virtual void EndElement(unsigned short* name);
    virtual void CharacterData(const wchar_t* text, int count);

    void* unk4;
    std::vector<std::wstring> items;
    bool unk18;
    char pad19[0x81c - 0x19];
    int unk81C;
    int unk820;
    int unk824;
    bool unk828;
    void* parser;
};
}

// FUNCTION: 0x0055D280
void GraphicsStructures::FontBuilderXML2::ReadAttributes(const wchar_t** attrs)
{
    int i = 0;
    const wchar_t* p = attrs[0];
    while (p != 0) {
        if (_wcsicmp(attrs[i], L"Spacing") == 0) {
            int v = _wtoi(attrs[i + 1]);
            ((ElementSink*)unk4)->SetSpacing(v);
        }
        i += 2;
        p = attrs[i];
    }
}
