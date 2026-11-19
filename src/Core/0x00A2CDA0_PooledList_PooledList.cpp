// Candidate for 0x00A2CDA0 PooledList::~PooledList.

namespace ECMemory {
void operator_delete(void* p);
}

class PooledList {
public:
    PooledList* list;
    void Clear();
    ~PooledList();
};

// FUNCTION: 0x00A2CDA0
PooledList::~PooledList() {
    PooledList* p = list;
    if (p != 0) {
        p->Clear();
        ECMemory::operator_delete(p);
    }
}
