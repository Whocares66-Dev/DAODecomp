#include "ECBase/ECString.h"

class GuiMovie {
public:
    unsigned int AddTokenObserver(ECBase::ECString* label, ECBase::ECString* tokenPath, ECBase::ECString* extra);
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void AddTokenObserver(GuiMovie* movie, const char* name);
};

struct FSValue {
    int type;
    int unk4;
    double value;
};

// FUNCTION: 0x0051B3E0
void GuiFSCommand::AddTokenObserver(GuiMovie* movie, const char* name)
{
    ECBase::ECString whole(name);
    unsigned p = whole.find(L' ', 0);
    unsigned s = p + 1;
    unsigned q = whole.find(L' ', s);
    ECBase::ECString a = whole.CheckedSubstring(0, p);
    ECBase::ECString b = whole.CheckedSubstring(s, q - p - 1);
    ECBase::ECString c = whole.CheckedSubstring(q + 1, 0xffffffff);
    int result = movie->AddTokenObserver(&a, &c, &b);
    FSValue v;
    v.type = 3;
    v.value = (double)(unsigned)result;
    movie->SetFSCommandReturnValue((int)&v);
}
