// Candidate for 0x00A37E80 PooledList::StepBack.

class PooledList {
public:
    static void* __stdcall StepBack(void** iterator);
};

// FUNCTION: 0x00A37E80
void* __stdcall PooledList::StepBack(void** iterator) {
    if (*iterator != 0) {
        if (**(int**)iterator == 0) {
            *iterator = 0;
            return 0;
        }
        *iterator = (void*)**(int**)iterator;
        return (void*)((*(int**)iterator)[2]);
    }
    return 0;
}
