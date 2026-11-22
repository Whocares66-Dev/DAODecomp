namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    unsigned length;
    int unk18;
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
    wstring substr(unsigned, unsigned) const;
    unsigned FUN_004C10F0(const wchar_t*, unsigned) const;

};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    using std::wstring::operator=;
    ECString operator+(const std::wstring&) const;
};
}
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    T* operator[](unsigned);
    unsigned size() const { return first == 0 ? 0 : last-first; }
};
}
namespace Console {
class ConsoleFunc {
public:
    virtual void* ExecuteNoArguments();
    virtual void* Execute(void*);
    virtual ~ConsoleFunc();
    virtual ECBase::ECString* vf0C();
};
class Console {
public:
    int pad0[0xdc/4];
    std::vector<ConsoleFunc*> unkDC;
    unsigned char unkEC, unkED, unkEE, unkEF;
    int unkF0, unkF4;
    ECBase::ECString unkF8;
    void FindMatchingFunctions(std::wstring*);
    void ExtendToCommonPrefix();
    void RunCommandWithoutArguments(std::wstring*, bool);
    void PrintCompletions();
    void AutoComplete();
};
}
// FUNCTION: 0x00843B80
void Console::Console::AutoComplete() {
    if (!unkED) {
        unkF0 = 0;
        std::wstring word(unkF8);
        unsigned length = word.length;
        unsigned pos = word.FUN_004C10F0(L" \t\n[]", length) + 1;
        if (pos == length) return;
        word = word.substr(pos, length-pos);
        FindMatchingFunctions(&word);
        if (unkDC.size() == 1) {
            unkF8 = unkF8.substr(0,pos);
            unkF8 = (unkF8 + *(*unkDC[0])->vf0C()) + std::wstring(L" ");
        } else if (unkDC.size() > 1) {
            ExtendToCommonPrefix();
        }
    }
    unkED = 1;
    if (unkDC.size() == 1) RunCommandWithoutArguments(&unkF8,false);
    if (unkDC.size() > 1) PrintCompletions();
}
