// Calls the callback at +0 with (this, a, b), else the callback at +8 with (a, b).
struct FeslCallback {
    void (__cdecl *selfFn)(FeslCallback*, int, int);
    int unk4;
    void (__cdecl *plainFn)(int, int);

    void FUN_004213E0(int a, int b);
};

// FUNCTION: 0x004213E0
void FeslCallback::FUN_004213E0(int a, int b)
{
    if (selfFn) {
        selfFn(this, a, b);
        return;
    }
    if (plainFn) {
        plainFn(a, b);
    }
}
