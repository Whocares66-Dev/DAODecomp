class PlaceableStateTable {
public:
    char pad0[0x1c];
    int useCount;
    ~PlaceableStateTable() throw();
};

namespace ECMemory {
    void operator_delete(void* p);
}

class AIEventList {
public:
    void* GetFrontNode();
    PlaceableStateTable* GetNodeValue(void* node);
    void* StepForward(void** iterator);
    void* RemoveNode(void* node);
};

class PlaceableStateTableCache : public AIEventList {
public:
    void PurgeUnused();
};

// FUNCTION: 0x00A3BF20
void PlaceableStateTableCache::PurgeUnused()
{
    void* node = GetFrontNode();
    while (node != 0) {
        PlaceableStateTable* t = GetNodeValue(node);
        if (t == 0 || t->useCount != 0) {
            StepForward(&node);
        } else {
            t->~PlaceableStateTable();
            ECMemory::operator_delete(t);
            RemoveNode(node);
            node = GetFrontNode();
        }
    }
}
