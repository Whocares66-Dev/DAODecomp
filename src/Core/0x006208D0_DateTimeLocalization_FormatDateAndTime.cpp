// FUNCTION: 0x006208D0
namespace DateTimeLocalization {
bool __cdecl ReadColumn(unsigned int columnHash, void* outString);
void __cdecl ApplyDateTimeFormat(unsigned long long time, void* formatInOut);

void __cdecl FormatDateAndTime(unsigned long long time, void* outString)
{
    if (ReadColumn(0x658dcbbf, outString))
    {
        ApplyDateTimeFormat(time, outString);
    }
}
}
