class Target {
public:
    void FUN_00989790(unsigned int a, void* b);
};

// Forwards its argument and the incremented value at +4 to the object at +0.
class Holder {
public:
    Target* target;
    unsigned int val;
    void FUN_00989B00(void* p);
};

// FUNCTION: 0x00989B00
void Holder::FUN_00989B00(void* p)
{
    target->FUN_00989790(val + 1, p);
}
