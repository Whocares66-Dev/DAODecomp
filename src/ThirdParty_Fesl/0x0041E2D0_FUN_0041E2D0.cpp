struct FeslObject {
    int pad[2];
    int entries[16];
    void FUN_0041E2D0(int value);
};

// FUNCTION: 0x0041E2D0
void FeslObject::FUN_0041E2D0(int value)
{
    int i = 0;
    while (i < 16) {
        if (entries[i] == 0) {
            entries[i] = value;
            return;
        }
        ++i;
    }
}
