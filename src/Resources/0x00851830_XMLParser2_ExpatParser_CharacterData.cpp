// Candidate for 0x00851830 XMLParser2::ExpatParser::CharacterData.

#include "XMLParser2/IBuilder.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T>
struct vector {
    T& back();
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
    IBuilder* b = unk4.back();
    if (b) {
        typedef void (__thiscall *CharacterDataCallback)(IBuilder*, const wchar_t*, int);
        // Expat dispatches this callback through byte offset 0x10 in the builder vtable.
        CharacterDataCallback* callbacks = *reinterpret_cast<CharacterDataCallback**>(b);
        callbacks[4](b, text, len);
    }
}
