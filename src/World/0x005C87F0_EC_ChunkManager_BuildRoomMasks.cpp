namespace ECBase {
template <class T> struct ECStaticArray {
    static T s_default;
};
}

class IRoomLayout {
public:
    void BuildVisibilityMasks(void* chunkManager);
};

namespace EC {
class ChunkManager {
public:
    void BuildRoomMasks();
    char pad0[0x424];
    IRoomLayout** roomLayouts;
    int roomLayoutCount;
};
}

template <> IRoomLayout* ECBase::ECStaticArray<IRoomLayout*>::s_default;

// FUNCTION: 0x005C87F0
void EC::ChunkManager::BuildRoomMasks()
{
    int n = roomLayoutCount;
    for (unsigned int i = 0; (int)i < n; ++i) {
        IRoomLayout** slot;
        if (i >= (unsigned int)roomLayoutCount)
            slot = &ECBase::ECStaticArray<IRoomLayout*>::s_default;
        else
            slot = &roomLayouts[i];
        if (*slot)
            (*slot)->BuildVisibilityMasks(this);
    }
}
