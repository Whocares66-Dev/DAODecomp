#pragma once

namespace InputMapper {
class KeyWord {
public:
    KeyWord() : word(0), state(0) {}
    KeyWord(const unsigned int *first, const unsigned int *second);
    void * StripModifiers(void *out);
    int operator<(const unsigned int *other) const;
    int operator==(const unsigned int *other) const;
    bool operator==(const unsigned int *other);
    bool operator!=(const unsigned int *other);
    unsigned int word;  // +0x0 own, 8 files; also: ? word (used, 3 files), ? unk0 (used, 1 files)
    unsigned int state;  // +0x4 own, 7 files; also: unsigned int unsigned short, state (used, 2 files), int state (used, 1 files), int unk4 (used, 1 files)
};
}
