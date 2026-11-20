class Stub {
public:
    virtual void unused();
    virtual void invoke(int, int, int*);
    Stub* GetDword_0x4();
};

// Invokes the wrapped object's second virtual method when present.
// FUNCTION: 0x00933C40
void FUN_0090CDB0(Stub* object, int value, int extra)
{
    Stub* target = object->GetDword_0x4();
    if (target)
        target->invoke(16, value, &extra);
}
