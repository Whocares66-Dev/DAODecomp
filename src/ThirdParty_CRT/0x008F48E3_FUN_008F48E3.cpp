// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
typedef void (__cdecl *RtcCallback)();

#pragma section(".rtc$TAA", read)
#pragma section(".rtc$TZZ", read)
extern "C" __declspec(allocate(".rtc$TAA")) RtcCallback const __rtc_taa[] = { 0 };
extern "C" __declspec(allocate(".rtc$TZZ")) RtcCallback const __rtc_tzz[] = { 0 };

// _RTC_Terminate calls each non-null runtime-check termination callback between the section markers.
// FUNCTION: 0x008F48E3
extern "C" void __cdecl FUN_008F48E3()
{
    for (RtcCallback const* entry = __rtc_taa + 1; entry < __rtc_tzz; ++entry) {
        if (*entry)
            (*entry)();
    }
}

