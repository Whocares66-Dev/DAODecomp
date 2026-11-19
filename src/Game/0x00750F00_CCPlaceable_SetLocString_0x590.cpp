namespace std {
class wstring {
public:
    int pad[6];
    wstring& operator=(const wstring& other);
};
}

struct LocString {
    unsigned char resolved;
    int stringId;
    std::wstring text;
    int pad20;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class CCPlaceable {
public:
    int pad0[0x590 / 4];
    LocString locString590;
    void SetLocString_0x590(void* record);
};

// FUNCTION: 0x00750F00
void CCPlaceable::SetLocString_0x590(void* record)
{
    unsigned char* r = (unsigned char*)record;
    locString590.resolved = *(unsigned char*)record;
    locString590.stringId = *(int*)(r + 4);
    locString590.text = *(std::wstring*)(r + 8);
    locString590.tlkFlag = *(r + 0x24);
    locString590.hasText = *(r + 0x25);
    locString590.isLiteral = *(r + 0x26);
}
