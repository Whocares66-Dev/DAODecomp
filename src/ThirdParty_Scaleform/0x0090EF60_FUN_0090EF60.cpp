struct FUN_0090EF60 {
    unsigned value;
    void Set(unsigned value, bool enabled);
};

// Stores the value and sets its high bit when enabled.
// FUNCTION: 0x0090EF60
void FUN_0090EF60::Set(unsigned value, bool enabled)
{
    this->value = value;
    if (enabled)
        this->value = value | 0x80000000;
}
