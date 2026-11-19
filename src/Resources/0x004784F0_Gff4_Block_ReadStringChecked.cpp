namespace std {
class wstring {
public:
    wstring();
};
}

namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    void* ReadStringChecked(void* out, unsigned int offset, int unused);
};

void* __cdecl ReadChildString(void* out, void* block, unsigned int offset);
}

// FUNCTION: 0x004784F0
void* Gff4::Block::ReadStringChecked(void* out, unsigned int offset, int unused)
{
    volatile int result = 0;
    if (offset + 4 <= this->size) {
        ReadChildString(out, this, offset);
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring();
    return out;
}
