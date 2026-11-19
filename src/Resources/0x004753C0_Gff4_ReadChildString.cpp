namespace std {
struct wstring {
    wstring();
};
}

namespace Gff4 {
struct Block {
    bool FindChild(unsigned int offset, void** child);
};
void* __cdecl ReadChildString(void* out, void* block, unsigned int offset);
}

namespace StringTable {
void* __cdecl GetStringAtOffset(void* out, void* blob, int offset);
}

// FUNCTION: 0x004753C0
void* __cdecl Gff4::ReadChildString(void* out, void* block, unsigned int offset)
{
    void* volatile local = 0;
    local = 0;
    Gff4::Block* b = (Gff4::Block*)block;
    if (b->FindChild(offset, (void**)&local)) {
        StringTable::GetStringAtOffset(out, local, 0);
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring();
    return out;
}
