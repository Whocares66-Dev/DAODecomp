typedef struct {
    virtual void f0();
    virtual void f1();
    virtual int f2();
} Interface;

// Returns the enclosing object for virtual type codes 2 through 5.
// FUNCTION: 0x0099AD70
void* __fastcall FUN_0099AD70(Interface* object)
{
    switch (object->f2()) {
    case 2: case 3: case 4: case 5:
        return (char*)object - 0x6c;
    default:
        return 0;
    }
}
