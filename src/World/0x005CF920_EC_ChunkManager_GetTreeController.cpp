extern char g_emptyString;

namespace EC {
class ChunkManager {
public:
    void* GetTreeController(int index);
    char pad0[0x80];
    char* unk80;
    int unk84;
};
}

// FUNCTION: 0x005CF920
void* __thiscall EC::ChunkManager::GetTreeController(int index)
{
    if (index <= unk84 && unk80 != 0) {
        return unk80 + index * 0x1c;
    }
    return &g_emptyString;
}
