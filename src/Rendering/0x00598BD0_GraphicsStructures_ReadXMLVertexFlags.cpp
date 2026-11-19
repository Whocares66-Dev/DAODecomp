namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[1];
    unsigned int size;
    int unk;
    wstring();
    ~wstring();
    void operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    std::wstring Trim(const wchar_t* chars);
};
}

class XML_Document_Node {
public:
    ECBase::ECString GetText();
};

extern wchar_t DAT_00af029c[];

class GraphicsStructures {
public:
    void ParseIntListText(void* text, void* intVector);
    void ReadXMLVertexFlags(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x00598BD0
void GraphicsStructures::ReadXMLVertexFlags(void* xmlNode, void* flatRef)
{
    std::wstring text;
    text = ((XML_Document_Node*)xmlNode)->GetText().Trim(DAT_00af029c);
    if (text.size > 0) {
        this->ParseIntListText(&text, (char*)this + 0x8c);
    }
}
