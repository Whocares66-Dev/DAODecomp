unsigned char* __cdecl _mbspbrk_l(const unsigned char* s, const unsigned char* control, void* locale);

#pragma optimize("s", on)
// FUNCTION: 0x008F5AF0
unsigned char* __cdecl _mbspbrk(const unsigned char* s, const unsigned char* control)
{
    return _mbspbrk_l(s, control, 0);
}
#pragma optimize("", on)
