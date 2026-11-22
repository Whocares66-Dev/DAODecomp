#define STDWSTRING_GS_BUFFER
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

namespace std {
class ios_base {
public:
    int* vbtable;
    int unk4[33];
    void clear(int state, bool reraise);
    ~ios_base();
};
class wostream {};
wostream& operator<<(wostream&, const char*);
template<class T> class char_traits;
template<class T> class allocator;
template<class C, class T, class A> class basic_stringstream : public ios_base {
public:
    basic_stringstream();
    wstring FUN_004D2660();
};
typedef basic_stringstream<wchar_t,char_traits<wchar_t>,allocator<wchar_t> > wstringstream;
}
class WideStringStream {
public:
    int* vbtable;
    WideStringStream* ResetWideStringStream(std::wstring s);
    __forceinline std::ios_base* ios() { return (std::ios_base*)((char*)this + vbtable[1]); }
    __forceinline std::wostream& output() { return *(std::wostream*)((char*)this + 8); }
    __forceinline WideStringStream& prefix() {
        std::wostream& out = reset();
        out << "(";
        return *this;
    }
    __forceinline void suffix() {
        reset();
        output() << ") ";
    }
    __forceinline std::wostream& reset() {
        std::ios_base* p = ios();
        int state = *(int*)((char*)p+0x28) ? 0 : 4;
        p->clear(state, false);
        return output();
    }
};
__forceinline const wchar_t* StringData(const std::wstring& s) {
    return s.cap >= 8 ? *(wchar_t* const*)s.buf : s.buf;
}
class Conversation {
public:
    LocString GetLineLocString(unsigned line);
    int GetLineIcon(int line);
    std::wstring GetString_0x0();
};
class ConversationData {
public:
    int pad[0xe8/4];
    void AddResponse(const void* text, int icon);
};
class Stub { public: static bool ReturnFalse(); };
class ECLog { public: static void __cdecl Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...); };
class EngineServices { public: static void* GetLog(); };
extern std::wstring g_emptyString;
class GameModeDialog {
public:
    int pad0[0x84/4];
    ConversationData conversationData;
    int pad16C[(0x1b4-0x16c)/4];
    bool continueWaitsForClick;
    char pad1B5[0x1c8-0x1b5];
    Conversation* conversation;
    std::wstring GetReplyIconLabel(int icon);
    void AddResponse(int reply_index);
    __forceinline void WriteReplyIcon(std::wstringstream& ss, int icon) {
        if (icon > 0)
            ((WideStringStream*)&ss)->prefix().ResetWideStringStream(GetReplyIconLabel(icon))->suffix();
    }
    __forceinline void LogResponse(std::wstringstream& ss) {
        if (Stub::ReturnFalse())
            ECLog::Log(EngineServices::GetLog(), L".\\GameModeDialog.cpp", 0x584, 0x2b,
                L"RESREF: %ls REPLY: %ls", StringData(conversation->GetString_0x0()), StringData(ss.FUN_004D2660()));
    }
};
__forceinline void CopyReply(Conversation*& conversation, int reply_index, LocString& text) {
    if (reply_index != -1)
        text = conversation->GetLineLocString(reply_index);
}
// FUNCTION: 0x00690810
void GameModeDialog::AddResponse(int reply_index)
{
    LocString text;
    CopyReply(conversation, reply_index, text);
    if (text.GetText()->size != 0) {
        std::wstringstream ss;
        int icon = conversation->GetLineIcon(reply_index);
        WriteReplyIcon(ss, icon);
        ((WideStringStream*)&ss)->ResetWideStringStream(*text.GetText());
        conversationData.AddResponse(&ss.FUN_004D2660(), icon);
        LogResponse(ss);
    } else if (continueWaitsForClick) {
        static LocString s_continueText(0x2c3aa);
        conversationData.AddResponse(s_continueText.GetText(), 0);
    } else {
        conversationData.AddResponse(&g_emptyString, 0);
    }
}
