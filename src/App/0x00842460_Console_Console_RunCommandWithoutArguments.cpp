namespace std {
class wstring {
public:
    int allocator;
    wchar_t buffer[8];
    unsigned size;
    unsigned capacity;

    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring substr(unsigned pos, unsigned len) const;
    unsigned FUN_004C10C0(const wchar_t* s, unsigned pos) const;
    unsigned FUN_004C1090(const wchar_t* s, unsigned pos) const;
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    ECString* Assign(const wchar_t* value);
};
}

class String {
public:
    std::wstring text;
    std::wstring ToLowerAscii() const;
};

namespace Console {
class ConsoleFunc {
public:
    virtual const std::wstring& ExecuteNoArguments() = 0;
};
}

namespace std {
template<class K, class V> class map {
public:
    V& FUN_006003E0(const K& key);
};
}

namespace Console {
class IConsole {
public:
    virtual ~IConsole();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void PrintAt(const std::wstring& text, int channel, bool flag, float seconds) = 0;
};

class Console : public IConsole {
public:
    std::map<std::wstring, ConsoleFunc*> Console_data;
    static float s_lineDuration;
    static ECBase::ECString s_result;
    const std::wstring& ExpandNestedCommands(const ECBase::ECString& text);
    const std::wstring& RunCommandWithoutArguments(const ECBase::ECString& line, bool quiet);
};
}

__forceinline unsigned consumeWord(const std::wstring& text, unsigned& cursor)
{
    unsigned old = cursor;
    cursor += text.FUN_004C1090(L" \t\n", cursor) - old;
    return old;
}

// FUNCTION: 0x00842460
const std::wstring& Console::Console::RunCommandWithoutArguments(const ECBase::ECString& line, bool quiet)
{
    if (line.text.size == 0) {
        s_result.Assign(L"");
    } else {
        std::wstring work(ExpandNestedCommands(line));
        unsigned cursor = work.FUN_004C10C0(L" \t\n", 0);
        unsigned pos = consumeWord(work, cursor);
        unsigned len = cursor - pos;
        String name = {work.substr(pos, len)};
        ConsoleFunc* command = Console_data.FUN_006003E0(name.ToLowerAscii());
        if (command == 0) {
            s_result.Assign(L"");
        } else {
            s_result.text = command->ExecuteNoArguments();
            if (!quiet) {
                PrintAt(s_result.text, 1, false, s_lineDuration);
            }
        }
    }
    return s_result.text;
}
