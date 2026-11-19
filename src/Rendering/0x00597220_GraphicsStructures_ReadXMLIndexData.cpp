namespace std {
struct wstring {
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    unsigned size;
    unsigned res;
    int extra;
    ~wstring();
};
}

namespace ECBase {
struct ECString {
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    unsigned size;
    unsigned res;
    int extra;
    ~ECString();
    std::wstring Trim(void* chars);
};
}

class XML_Document_Node {
public:
    ECBase::ECString GetText();
};

extern int DAT_00af029c;

class GraphicsStructures {
public:
    int pad0[0x6c / 4];
    int unk6C[12];
    char unk9C;
    unsigned char flag9D;

    void ParseIntListText(void* text, void* intVector);
    void ReadXMLIndexData(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x00597220
void GraphicsStructures::ReadXMLIndexData(void* xmlNode, void* flatRef)
{
    std::wstring trimmed = ((XML_Document_Node*)xmlNode)->GetText().Trim((void*)&DAT_00af029c);
    ParseIntListText(&trimmed, unk6C);
    flag9D = 1;
}
