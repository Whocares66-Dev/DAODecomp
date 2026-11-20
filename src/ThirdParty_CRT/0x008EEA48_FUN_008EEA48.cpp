// 0x008EE8CD _forcdecpt_l: two stack arguments (string, locale), __cdecl
void __cdecl _forcdecpt_l(char* s, void* locale);

#pragma optimize("s", on)
// FUNCTION: 0x008EEA48
void __cdecl FUN_008EEA48(char* param_1)
{
    _forcdecpt_l(param_1, 0);
}
#pragma optimize("", on)
