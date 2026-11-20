int __cdecl _iswspace(unsigned int c);
// FUNCTION: 0x009851C0
bool FUN_009851C0(unsigned int c)
{
    return _iswspace(c) != 0;
}
