#include <windows.h>

namespace std {
class __declspec(align(4)) wstring {
public:
    int allocator; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned size, capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

class LocalizedLineText {
    __declspec(align(4)) char buffer[sizeof(std::wstring)];
    __forceinline std::wstring* text() { return reinterpret_cast<std::wstring*>(buffer); }

public:
    __forceinline LocalizedLineText(const std::wstring& source) {
        text()->std::wstring::wstring(source);
    }

    __forceinline ~LocalizedLineText() { text()->~wstring(); }
};

class LocString {
public:
    unsigned char resolved;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag, hasText, isLiteral;
    const std::wstring& GetText();
};

class ConversationFile {
public:
    const wchar_t* LineCondPlotGuid(unsigned int line);
    int LineCondPlotFlag(unsigned int line);
    bool LineCondPlotTest(unsigned int line);
};

class Conversation {
public:
    char pad0[0x20];
    void* dlgData;
    char pad1[0x6c];
    unsigned int passedLineCount;
    bool RunLineConditionScript(int line);
    bool WasLineSeenInGame(int line);
    bool WasLineUsedThisConversation(int line);
    LocString GetLineText(unsigned int line);
    bool PlotConditionHolds(void* plotGuid, int flag, bool expected);
    bool IsLineAvailable(unsigned int line);
};

// FUNCTION: 0x007F0D30
bool Conversation::IsLineAvailable(unsigned int line)
{
    bool underLimit = passedLineCount < 1000u;
    bool scriptOk = RunLineConditionScript(line);
    ConversationFile* file = reinterpret_cast<ConversationFile*>(&dlgData);
    bool holds;
    {
        std::wstring guid(file->LineCondPlotGuid(line));
        holds = PlotConditionHolds(&guid, file->LineCondPlotFlag(line), file->LineCondPlotTest(line) != 0);
    }
    bool notSeen = !WasLineSeenInGame(line);
    bool notUsed = !WasLineUsedThisConversation(line);
    unsigned char combined = notUsed & notSeen & holds & scriptOk & underLimit;
    underLimit = (combined & 1) != 0;
    if (!underLimit) {
        LocalizedLineText copy(reinterpret_cast<Conversation*>(file)->GetLineText(line).GetText());
    }
    return underLimit;
}


