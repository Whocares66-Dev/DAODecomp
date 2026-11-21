long __cdecl _strtol(const char* string, char** endptr, int base);

// The CRT's size optimization passes the string directly from its stack slot.
#pragma optimize("s", on)
// FUNCTION: 0x008E53AC
long __cdecl atol(const char* string)
{
    return _strtol(string, 0, 10);
}
#pragma optimize("", on)
