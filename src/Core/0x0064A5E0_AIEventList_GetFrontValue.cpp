// Candidate for 0x0064A5E0 AIEventList::GetFrontValue. Check: python tools/daocheck.py <this file>

class AIEventList {
public:
    int* firstEvent;
    void* GetFrontValue();
};

// FUNCTION: 0x0064A5E0
void* AIEventList::GetFrontValue()
{
    int* node = firstEvent;
    if (*node == 0) {
        return 0;
    }
    return (void*)((int*)*node)[2];
}
