#include <wchar.h>
namespace ECBase {
class ECString {
public:
    int unk0; void* data4; int unk8; int unkC; int unk10; int unk14; unsigned capacity18;
    static wchar_t s_emptyChars;
    int FUN_004C03F0(const wchar_t* chars, unsigned start, unsigned len);
    int Find(const wchar_t* chars, unsigned start);
};
}
// FUNCTION: 0x004C0FB0
int ECBase::ECString::Find(const wchar_t* chars, unsigned start)
{
    if (!chars) chars = &s_emptyChars;
    if (start > (unsigned)unk14) return -1;
    return FUN_004C03F0(chars, start, wcslen(chars));
}
