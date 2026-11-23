#include <string>
namespace std {
template<> wstring::~basic_string();
}
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
class Conversation;
class LocString {
public:
    LocString();
    __forceinline LocString(Conversation* conversation, unsigned int line, const LocString& defaultValue);
    __forceinline ~LocString() { ((std::wstring*)textStorage)->~basic_string(); }
    int a;
    int b;
    int textStorage[sizeof(std::wstring) / sizeof(int)];
    int c;
};
class Conversation { public: Gff4::StructReader* GetLine(void* out, unsigned int index); LocString GetLineText(unsigned int line); };
__forceinline LocString::LocString(Conversation* conversation, unsigned int line, const LocString& defaultValue) {
    int buf[4];
    conversation->GetLine(buf, line)->GetLocalisedString(this, 0x2fa9, &defaultValue);
}
// FUNCTION: 0x007EF520
LocString Conversation::GetLineText(unsigned int line) {
    return LocString(this, line, LocString());
}
