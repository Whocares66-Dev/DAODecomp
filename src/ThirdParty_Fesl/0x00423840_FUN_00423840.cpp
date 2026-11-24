#include <windows.h>
const char* FUN_0041E700();
static struct {
    virtual void slot0();
    virtual void slot1(int, int, const char*);
    void FUN_0041E610(int, int, float);
    // Reports the operating system and available disk space.
    // FUNCTION: 0x00423840
    void FUN_00423840() {
        slot1(0x48445752, 0x4f505359, FUN_0041E700());
        float space = 0.0f;
        LARGE_INTEGER available;
        if (GetDiskFreeSpaceExA(0, (PULARGE_INTEGER)&available, 0, 0))
            space = (float)(available.QuadPart * 9.313225746154785e-10);
        FUN_0041E610(0x48445752, 0x48445350, space);
    }
} object;
void invoke() { object.FUN_00423840(); }
