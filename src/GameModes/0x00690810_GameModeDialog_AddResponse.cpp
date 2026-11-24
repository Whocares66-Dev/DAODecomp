#include <sstream>
#include <StdWString.h>
#define LOCSTRING_ASSIGN
#include <LocString.h>
__forceinline LocString& LocString::operator=(const LocString& src) {
    resolved = src.resolved;
    stringId = src.stringId;
    text = src.text;
    tlkFlag = src.tlkFlag;
    hasText = src.hasText;
    isLiteral = src.isLiteral;
    return *this;
}

// 0x0050F440: writes the string into the stream and returns it. Under the whole-program build the stream comes in ecx
// (an LTCG convention, see CLAUDE.md); per file it is a plain argument.
std::wstringstream* ResetWideStringStream(std::wstringstream* ss, ECBase::ECString s);

class Conversation {
public:
    LocString GetLineLocString(unsigned line);
    int GetLineIcon(int line);
    ECBase::ECString GetString_0x0();
};
class ConversationData {
public:
    int pad[0xe8/4];
    void AddResponse(const void* text, int icon);
};
class Stub { public: static bool ReturnFalse(); };
class ECLog { public: static void __cdecl Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...); };
class EngineServices { public: static void* GetLog(); };
extern ECBase::ECString g_emptyString;
class GameModeDialog {
public:
    int pad0[0x84/4];
    ConversationData conversationData;
    int pad16C[(0x1b4-0x16c)/4];
    bool continueWaitsForClick;
    char pad1B5[0x1c8-0x1b5];
    Conversation* conversation;
    ECBase::ECString GetReplyIconLabel(int icon);
    void AddResponse(int reply_index);
    __forceinline void WriteReplyIcon(std::wstringstream& ss, int icon) {
        if (icon > 0) {
            ss.clear();
            ss << "(";
            std::wstringstream* out = ResetWideStringStream(&ss, GetReplyIconLabel(icon));
            out->clear();
            *out << ") ";
        }
    }
    __forceinline void LogResponse(std::wstringstream& ss) {
        if (Stub::ReturnFalse())
            ECLog::Log(EngineServices::GetLog(), L".\\GameModeDialog.cpp", 0x584, 0x2b,
                L"RESREF: %ls REPLY: %ls", conversation->GetString_0x0().c_str(), ss.str().c_str());
    }
};
__forceinline void CopyReply(Conversation*& conversation, int reply_index, LocString& text) {
    if (reply_index != -1)
        text = conversation->GetLineLocString(reply_index);
}
// LTCG: the exe builds the wstringstream with an argument-free call to 0x004D2A20 (a whole-program specialization
// of the constructor) and passes it to ResetWideStringStream 0x0050F440 in ecx; per file both are ordinary calls.
// Otherwise written as the original; set aside for the whole-program build instead of matching through fake streams.
// FUNCTION: 0x00690810
void GameModeDialog::AddResponse(int reply_index)
{
    LocString text;
    CopyReply(conversation, reply_index, text);
    if (text.GetText()->size() != 0) {
        std::wstringstream ss;
        int icon = conversation->GetLineIcon(reply_index);
        WriteReplyIcon(ss, icon);
        ResetWideStringStream(&ss, *text.GetText());
        conversationData.AddResponse(&ss.str(), icon);
        LogResponse(ss);
    } else if (continueWaitsForClick) {
        static LocString s_continueText(0x2c3aa);
        conversationData.AddResponse(s_continueText.GetText(), 0);
    } else {
        conversationData.AddResponse(&g_emptyString, 0);
    }
}
