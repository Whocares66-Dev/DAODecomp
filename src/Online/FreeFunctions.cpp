namespace Online
{

// FUNCTION: 0x00474710
unsigned int __stdcall MapTelemetryCategory(unsigned int code)
{
    switch (code)
    {
    case 0x47414d45:
        return 0x474d4f52;
    case 0x43484152:
        return 0x434d4f52;
    case 0x45555453:
        return 0x454d4f52;
    case 0x48445752:
        return 0x484d4f52;
    case 0x4f4e474d:
        return 0x4f4d4f52;
    default:
        return 0x554d4f52;
    }
}

} // namespace Online
