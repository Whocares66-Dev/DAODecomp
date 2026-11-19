// Candidate for 0x00A37E60 PooledList::StepForward.

class PooledList {
public:
    static void* __stdcall StepForward(void** iterator);
};

// FUNCTION: 0x00A37E60
void* __stdcall PooledList::StepForward(void** iterator) {
    void* node = *iterator;
    if (node == 0) {
        return 0;
    }
    void* next = *(void**)((char*)node + 4);
    if (next == 0) {
        *iterator = next;
        return 0;
    }
    *iterator = next;
    return *(void**)((char*)next + 8);
}
