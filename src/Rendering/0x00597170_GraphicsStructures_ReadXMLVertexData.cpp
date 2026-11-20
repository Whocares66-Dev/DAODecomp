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
    int pad0[0x5c / 4];
    int unk5C[16];
    char unk9C;
    unsigned char flag9D;

    void ParseFloatListText(void* text, void* intVector);
    void ReadXMLVertexData(void* xmlNode, void* flatRef);
};

// FUNCTION: 0x00597170
void GraphicsStructures::ReadXMLVertexData(void* xmlNode, void* flatRef)
{
    std::wstring trimmed = ((XML_Document_Node*)xmlNode)->GetText().Trim((void*)&DAT_00af029c);
    ParseFloatListText(&trimmed, unk5C);
    unk9C = 1;
}

