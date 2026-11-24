#include "ECBase/ECString.h"
// Candidate for 0x0051D4B0 GuiFSCommand::FormatFloat. Check: python tools/daocheck.py <this file>


class String {
public:
    int WideToLong();
};

class DateTimeLocalization {
public:
    static bool FormatNumber(ECBase::ECString* number, ECBase::ECString* out, int decimals);
};

struct FSCommandValue {
    int type;
    int unk4;
    const wchar_t* str;
    int unkC;
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void FormatFloat(GuiMovie* movie, const char* text);
};

// FUNCTION: 0x0051D4B0
void GuiFSCommand::FormatFloat(GuiMovie* movie, const char* text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    ECBase::ECString first = str.CheckedSubstring(0, pos);
    ECBase::ECString rest = str.CheckedSubstring(pos + 1, 0xffffffff);
    ECBase::ECString result;
    int decimals = ((String*)&first)->WideToLong();
    DateTimeLocalization::FormatNumber(&rest, &result, decimals);
    const wchar_t* s = result.c_str();
    FSCommandValue v;
    v.type = 5;
    v.str = s;
    movie->SetFSCommandReturnValue((int)&v);
}
