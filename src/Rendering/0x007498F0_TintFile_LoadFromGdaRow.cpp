#include <intrin.h>
#include <stddef.h>

namespace std {
struct wstring {
    char storage[0x14];
    size_t length;
    size_t capacity;
    ~wstring();
};
}

class TintBlock;
class TintFile {
public:
    bool LoadFromGdaRow(uintptr_t blockAddress, int row, int tableId);
    bool Load(TintBlock* block, std::wstring* name);
    static std::wstring __cdecl GetFileNameFromGdaRow(int row, int table);
};

// The first stack argument carries a TintBlock*. Read its address after the entry barrier
// so VC8 keeps the destination in EDI across the filename lookup.
// FUNCTION: 0x007498F0
bool TintFile::LoadFromGdaRow(volatile uintptr_t blockAddress, int row, int tableId)
{
    _ReadWriteBarrier();
    TintBlock* block = reinterpret_cast<TintBlock*>(blockAddress);
    std::wstring name = GetFileNameFromGdaRow(row, tableId);
    if (name.length != 0) {
        return Load(block, &name);
    }
    return false;
}
