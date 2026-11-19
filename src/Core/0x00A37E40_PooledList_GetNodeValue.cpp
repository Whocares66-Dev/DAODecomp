// Candidate for 0x00A37E40 PooledList::GetNodeValue.

class PooledList {
public:
    void* GetNodeValue(void* node);
};

// FUNCTION: 0x00A37E40
void* PooledList::GetNodeValue(void* node) {
    if (node == 0) {
        return 0;
    }
    return *(void**)((char*)node + 8);
}
