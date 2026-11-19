// Candidate for 0x006208A0 DateTimeLocalization::FormatDate.

namespace DateTimeLocalization {
bool __cdecl ReadColumn(unsigned int columnHash, void* outString);
void __cdecl ApplyDateTimeFormat(unsigned long long time, void* formatInOut);
}

// FUNCTION: 0x006208A0
void __cdecl DateTimeLocalization_FormatDate(unsigned long long time, void* outString)
{
    if (DateTimeLocalization::ReadColumn(0x10d9d04a, outString))
    {
        DateTimeLocalization::ApplyDateTimeFormat(time, outString);
    }
}
