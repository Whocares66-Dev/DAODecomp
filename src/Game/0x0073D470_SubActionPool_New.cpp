#include <new>

class SubAction {
public:
    SubAction();
};

class SubActionPool {
public:
    void* AllocateSubAction();
    void* New();
};

// FUNCTION: 0x0073D470
void* SubActionPool::New()
{
    SubAction* sub = (SubAction*)AllocateSubAction();
    if (sub != 0) {
        new (sub) SubAction();
    }
    return sub;
}
