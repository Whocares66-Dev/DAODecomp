double __cdecl _atof_l(const char* string, void* locale);

#pragma optimize("s", on)
// FUNCTION: 0x008E51B8
double __cdecl _atof(const char* string)
{
    return _atof_l(string, 0);
}
#pragma optimize("", on)
