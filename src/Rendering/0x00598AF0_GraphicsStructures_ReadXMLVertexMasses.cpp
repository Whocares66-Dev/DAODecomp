namespace std {
class wstring {
public:
    wchar_t pad0[10];
    unsigned int size;
    int pad1;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    std::wstring Trim(void* chars);
};
}

extern int DAT_00af029c;

class XML_Document_Node {
public:
    ECBase::ECString GetText();
};

class GraphicsStructures {
public:
    int pad[31];
    void ParseFloatListText(void* text, void* floatVector);
    void ReadXMLVertexMasses(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x00598AF0
void GraphicsStructures::ReadXMLVertexMasses(void* xmlNode, void* flatRef)
{
    std::wstring text;
    text = ((XML_Document_Node*)xmlNode)->GetText().Trim(&DAT_00af029c);
    if (text.size > 0) {
        ParseFloatListText(&text, (char*)this + 0x7c);
    }
}
