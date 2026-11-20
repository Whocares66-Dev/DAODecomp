// Returns the slot of local register `index` in a register stack: the top entries are counted down from +0x6c, past the top it logs and returns this+0x28.
class RegisterStack {
public:
    char pad0[0x28];
    char pad1[0x40];
    char* stackBase;     // +0x68
    unsigned count;      // +0x6c

    char* GetLocalSlot(unsigned index);
};

void FUN_00933C40(RegisterStack* self, const char* fmt, unsigned index, unsigned count);

// FUNCTION: 0x009348F0
char* RegisterStack::GetLocalSlot(unsigned index)
{
    if (index >= count) {
        FUN_00933C40(this, "Invalid local register %d, stack only has %d entries\n", index, count);
        return (char*)this + 0x28;
    }
    return stackBase + (count - index - 1) * 16;
}
