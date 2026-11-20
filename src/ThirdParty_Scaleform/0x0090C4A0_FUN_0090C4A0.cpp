typedef struct {
    virtual void unused();
    virtual void invoke(int, int, int*);
} Interface;

// Calls the object's second virtual function with the remaining arguments.
// FUNCTION: 0x0090C4A0
void FUN_0090C4A0(char* p, int value, int arg)
{
    Interface* object = p ? (Interface*)(p - 0x14) : 0;
    object->invoke(0x10, value, &arg);
}
