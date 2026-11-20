#include <windows.h>

namespace std {
class wstring {
public:
    int alloc;
    union { unsigned short buf[8]; unsigned short* ptr; } u;
    unsigned size;
    unsigned res;
    const unsigned short* c_str() const { return res >= 8 ? u.ptr : u.buf; }
    ~wstring();
};
}

struct Item {
    int pad[47];
};

struct Slot {
    std::wstring name;
    int pad[3];
};

class NameRegistry {
public:
    unsigned HashName(const unsigned short* name);
    unsigned HashName(std::wstring* name);
    int RemoveEntry(int kind, int index);
private:
    int pad0;
    Slot* slots;                // +0x04
    int pad1[(0xff4 - 0x8) / 4];
    void* ptrFF4;               // +0xff4
    int pad2[(0x1428 - 0xff8) / 4];
    Item* items;                // +0x1428
    int pad3[(0x151c - 0x142c) / 4];
    std::wstring* names;        // +0x151c
};

// FUNCTION: 0x00A325D0
int NameRegistry::RemoveEntry(int kind, int index)
{
    unsigned hash = 0;
    if (kind == 1) {
        hash = HashName((std::wstring*)&items[index]);
    }
    else if (kind == 2) {
        hash = HashName(slots[index].name.c_str());
    }
    else if (kind == 3) {
        hash = HashName(&names[index]);
    }

    unsigned slot = hash & 0x3fff;
    unsigned last = (slot - 1) & 0x3fff;
    for (; ((*(unsigned*)((int)ptrFF4 + slot * 12) != hash ||
             *(int*)((int)ptrFF4 + slot * 12 + 4) != kind) ||
            *(int*)((int)ptrFF4 + slot * 12 + 8) != index) &&
           slot != last;
         slot = (slot + 1) & 0x3fff) {
    }

    int off = slot * 12;
    if (*(int*)((int)ptrFF4 + off + 4) == kind &&
        *(int*)((int)ptrFF4 + off + 8) == index &&
        *(unsigned*)((int)ptrFF4 + off) == hash) {
        *(int*)((int)ptrFF4 + off) = 0;
        *(int*)((int)ptrFF4 + off + 4) = 0;
        *(int*)((int)ptrFF4 + off + 8) = 0;
    }
    return 0;
}
