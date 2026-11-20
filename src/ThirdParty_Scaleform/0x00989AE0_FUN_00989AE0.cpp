class Target {
public:
    void FUN_00989790(unsigned int a, void* b);
};

// Forwards its argument and the value at +4 to the object at +0.
class Holder {
public:
    Target* target;
    unsigned int val;
    void FUN_00989AE0(void* p);
};

// FUNCTION: 0x00989AE0
void Holder::FUN_00989AE0(void* p)
{
    target->FUN_00989790(val, p);
}
