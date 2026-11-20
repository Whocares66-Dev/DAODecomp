struct FUN_0041E300 {
    int pad0[2];
    int entries[16];
    void Remove(int value);
};

// Searches the 16 slots at +8 and clears the first slot equal to value.
// FUNCTION: 0x0041E300
void FUN_0041E300::Remove(int value)
{
    for (int i = 0; i < 16; ++i) {
        if (entries[i] == value) {
            entries[i] = 0;
            return;
        }
    }
}
