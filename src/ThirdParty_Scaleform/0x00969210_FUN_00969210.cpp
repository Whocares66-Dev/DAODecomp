struct Object {
    void First(int value);
    void Second(int value);
    void FUN_00969210(int value);
};

// Forwards to the object stored at +0x1B4.
// FUNCTION: 0x00969210
void Object::FUN_00969210(int value)
{
    First(1);
    ((Object*)*(int*)((char*)this + 0x1B4))->Second(value);
}
