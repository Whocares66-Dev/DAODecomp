#include <string.h>
struct FreeListOwner;
struct RefObj {
    void* unk0;
    FreeListOwner* unk4;
    RefObj* unk8;
    int unkC;
    unsigned unk10;
    unsigned unk14;
    void FUN_009802B0();
};
struct FreeListOwner {
    int unk0;
    RefObj* unk4;
    int pad8[3];
    RefObj unk14;
    RefObj* FUN_009803E0(const char* text, unsigned length);
};
struct State {
    const char* cur;
    const char* end;
    const char* delimiters;
    RefObj* value;
    bool FUN_009339B0(char* out);
};
// Scans to a delimiter and updates the retained substring.
// FUNCTION: 0x009339B0
bool State::FUN_009339B0(char* out) {
    const char* const start = cur;
    if (start >= end)
        return false;

    do {
        const int ch = *cur;
        if (strchr(delimiters, ch))
            break;
        ++cur;
    } while (static_cast<const char* volatile&>(cur) < end);

    *out = *cur;

    RefObj* next;
    if (start != cur && cur <= end) {
        FreeListOwner* owner = value->unk4;
        next = owner->FUN_009803E0(start, cur - start);
    } else {
        next = &value->unk4->unk14;
    }

    next->unkC += 2;
    RefObj* old = value;
    if (--old->unkC == 0)
        old->FUN_009802B0();
    value = next;
    if (--next->unkC == 0)
        next->FUN_009802B0();

    ++cur;
    return true;
}

