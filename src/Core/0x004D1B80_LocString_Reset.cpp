namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
    int unk[7];
};
}

#include <LocString.h>

// FUNCTION: 0x004D1B80
void LocString::Reset()
{
    talkTableId = -1;
    text.Assign(L"");
    unk0 = 0;
    tlkFlag = 0;
    hasText = 0;
    isLiteral = 0;
}
