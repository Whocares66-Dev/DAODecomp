namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

struct LocString {
    unsigned char resolved;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class Journal {
public:
    int pad0[0x1a4 / 4];
    LocString storyText;
    void SetStoryText(LocString* tlkString);
};

// FUNCTION: 0x006EAF40
void Journal::SetStoryText(LocString* tlkString) {
    storyText.resolved = tlkString->resolved;
    storyText.stringId = tlkString->stringId;
    storyText.text.operator=(tlkString->text);
    storyText.tlkFlag = tlkString->tlkFlag;
    storyText.hasText = tlkString->hasText;
    storyText.isLiteral = tlkString->isLiteral;
}
