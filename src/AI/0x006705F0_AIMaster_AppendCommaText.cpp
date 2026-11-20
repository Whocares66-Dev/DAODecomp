// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x004C3360 and 0x004BF350 are library-named std::operator+ but they are called with ecx = this (&scriptNames, then the temp), a hidden return buffer and one text arg on the stack, ret 8: that is the wstring member shape (std::wstring::operator+(const wchar_t*) const, and operator+(wchar_t) const). A free std::operator+ would push 3 args with no ecx. Candidate matches all bytes (0 differ): if (recordScriptNames != 0) scriptNames = (scriptNames + text) + L','; with the wstring stand-in. Score 4 is only the 1 reference name problem (0x004BF350 vs std::operator+). If the library's free-function form is right (LTCG passing left in ecx), the keeper should confirm; otherwise rename.
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* rhs) const;
    wstring operator+(wchar_t c) const;
    wstring& operator=(const wstring& other);
};
}

class AIMaster {
public:
    void AppendCommaText(const wchar_t* text);
    char pad0[0x74];
    int recordScriptNames;
    std::wstring scriptNames;
};

// FUNCTION: 0x006705F0
void AIMaster::AppendCommaText(const wchar_t* text)
{
    if (recordScriptNames != 0) {
        scriptNames = (scriptNames + text) + L',';
    }
}
