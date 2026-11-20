typedef struct {
    virtual void unused();
    virtual void invoke(int, int, int*);
} Interface;

// Calls the object's second virtual function with the remaining arguments.
// FUNCTION: 0x00917490
void FUN_00917490(char* p, int value, int arg)
{
    Interface* object = p ? (Interface*)(p - 0x14) : 0;
    object->invoke(0x11, value, &arg);
}
