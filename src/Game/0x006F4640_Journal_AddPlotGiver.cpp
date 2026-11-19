namespace ECBase {
template<class T> struct ECDynArray {
    template<class U> int VectorIndexOf(U* value);
    void push_back(void* value);
    int pad[4];
};
}

class Journal {
public:
    char pad0[0x108];
    ECBase::ECDynArray<unsigned int> plotGiverIds;
    void RebuildPlotGivers();
    void AddPlotGiver(unsigned int objectId);
};

// FUNCTION: 0x006F4640
void Journal::AddPlotGiver(unsigned int objectId) {
    ECBase::ECDynArray<unsigned int>* list = &plotGiverIds;
    if (list->VectorIndexOf<unsigned int>(&objectId) == -1) {
        list->push_back(&objectId);
    }
    RebuildPlotGivers();
}
