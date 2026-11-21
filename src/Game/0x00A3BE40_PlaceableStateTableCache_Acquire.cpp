namespace ECBase {
class ECString {
public:
    int unk0[7];
    bool operator==(const ECString& other);
};
}

class PlaceableStateTable {
public:
    PlaceableStateTable(ECBase::ECString* tableName);
    ~PlaceableStateTable() throw();
    ECBase::ECString name;
    int useCount;
    int stateCount;
    class Row;
    Row* rows;
};

namespace ECMemory {
    void operator_delete(void* p);
}

void* operator_new(unsigned int size);

class AIEventList {
public:
    void* GetFrontNode();
    PlaceableStateTable* GetNodeValue(void* node);
    void* StepForward(void** iterator);
    void PushBack(PlaceableStateTable* t);
};

class PlaceableStateTableCache : public AIEventList {
public:
    PlaceableStateTable* Acquire(ECBase::ECString* tableName);
};

__forceinline PlaceableStateTable* FinishAcquire(PlaceableStateTable* result)
{
    if (result)
        ++result->useCount;
    return result;
}

// FUNCTION: 0x00A3BE40
PlaceableStateTable* PlaceableStateTableCache::Acquire(ECBase::ECString* tableName)
{
    void* node = GetFrontNode();
    PlaceableStateTable* t = 0;
    while (node != 0) {
        t = GetNodeValue(node);
        if (t != 0 && *tableName == t->name) {
            return FinishAcquire(t);
        }
        StepForward(&node);
    }
    t = new PlaceableStateTable(tableName);
    if (t) {
        if (t->stateCount > 0) {
            PushBack(t);
        } else {
            delete t;
            t = 0;
        }
    }
    return FinishAcquire(t);
}
