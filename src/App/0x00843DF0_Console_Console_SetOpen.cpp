#include <vector>
#include <string>

namespace Console {
class Console {
public:
    int pad0[0xbc / 4];
    std::vector<std::wstring> history;
    int pad1[(0xec - 0xcc) / 4];
    unsigned char unkEC;
    unsigned char unkED;
    unsigned char unkEE;
    unsigned char unkEF;
    int unkF0;
    int unkF4;
    std::wstring text;
    void ClearInput();
    void SetOpen(unsigned char open);
};
}

// FUNCTION: 0x00843DF0
void Console::Console::SetOpen(unsigned char open)
{
    unkEC = open;
    if (open == 1) {
        ClearInput();
        unkEE = 0;
        unkF4 = (int)history.size();
        return;
    }
    if (text.size() > 0) {
        history.push_back(text);
    }
}
