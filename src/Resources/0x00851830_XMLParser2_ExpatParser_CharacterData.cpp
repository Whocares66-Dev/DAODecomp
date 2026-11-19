// Candidate for 0x00851830 XMLParser2::ExpatParser::CharacterData.

namespace XMLParser2 {
class IBuilder {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void CharacterData(const wchar_t* text, int len);
};
}

namespace std {
template<class T>
struct vector {
    T* back();
};
}

namespace XMLParser2 {
class ExpatParser {
public:
    void* parser;
    std::vector<IBuilder*> unk4;
    void CharacterData(const wchar_t* text, int len);
};
}

// FUNCTION: 0x00851830
void XMLParser2::ExpatParser::CharacterData(const wchar_t* text, int len) {
    IBuilder* b = *unk4.back();
    if (b) {
        b->CharacterData(text, len);
    }
}
