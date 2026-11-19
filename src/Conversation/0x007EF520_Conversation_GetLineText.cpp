namespace std { class wstring { public: int pad[7]; ~wstring(); }; }
class LocString { public: LocString(); int a; int b; std::wstring text; int c; };
namespace Gff4 { class StructReader { public: LocString GetLocalisedString(unsigned int fieldId, const LocString& defaultValue); int pad[4]; }; }
class Conversation { public: Gff4::StructReader* GetLine(void* out, unsigned int index); LocString GetLineText(unsigned int line); };
// FUNCTION: 0x007EF520
LocString Conversation::GetLineText(unsigned int line) {
    int buf[4];
    return GetLine(buf, line)->GetLocalisedString(0x2fa9, LocString());
}
