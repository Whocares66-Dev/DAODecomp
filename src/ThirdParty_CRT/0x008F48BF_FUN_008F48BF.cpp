// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
typedef void (__cdecl *Initializer)();

#pragma section(".rtc$IAA", read)
#pragma section(".rtc$IZZ", read)
extern "C" {
    __declspec(allocate(".rtc$IAA")) extern Initializer const __rtc_iaa[1];
    __declspec(allocate(".rtc$IZZ")) extern Initializer const __rtc_izz[1];
}

struct InitializerRange {
    Initializer const (&first)[1];
    Initializer const (&last)[1];
};
static const InitializerRange bounds = { __rtc_iaa, __rtc_izz };


// Calls each non-null RTC initializer between the two linker sentinels.
// FUNCTION: 0x008F48BF
void FUN_008F48BF()
{
    Initializer const* entry = __rtc_iaa + 1;
    Initializer const* limit = __rtc_izz;
    for (; entry < limit; ++entry) {
        if (*entry)
            (*entry)();
    }
}

