struct Core {
    template<class T> void VectorRemoveValue(T value);
};

namespace ECBase {
template<class T> struct ECDynArray : Core {
    int pad[4];
};
}

class Journal {
public:
    char pad0[0x108];
    ECBase::ECDynArray<unsigned int> plotGiverIds;
    void RebuildPlotGivers();
    void RemovePlotGiver(int objectId);
};

// FUNCTION: 0x006F4680
void Journal::RemovePlotGiver(int objectId) {
    plotGiverIds.VectorRemoveValue<void*>(&objectId);
    RebuildPlotGivers();
}
