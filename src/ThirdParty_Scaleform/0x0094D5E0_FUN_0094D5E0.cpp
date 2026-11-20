struct UnknownObject {
    int pad0[23];
    unsigned value;
    int pad60;
    unsigned counter;
    void FUN_0094D5E0(unsigned* out);
};

// Advances the object's counter and optionally returns its prior value.
// FUNCTION: 0x0094D5E0
void UnknownObject::FUN_0094D5E0(unsigned* out)
{
    if (out != 0)
        *out = value;
    ++counter;
    value = counter;
}
