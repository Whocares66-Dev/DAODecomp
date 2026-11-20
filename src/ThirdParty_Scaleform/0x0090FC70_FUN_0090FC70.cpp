int** __fastcall FUN_0090F280(int** p);
int __stdcall FUN_0090E7B0(int* p);
int __cdecl _towupper(int c);
struct Obj {
    void FUN_0090F450(unsigned int ch);
    void* FUN_0090FC70(void* param_1);
};
// Converts each character to uppercase and appends it to the output.
// FUNCTION: 0x0090FC70
void* Obj::FUN_0090FC70(void* param_1)
{
 int local = *(int*)this + 0xc;
 FUN_0090F280((int**)param_1);
 int c = FUN_0090E7B0(&local);
 while(c) { ((Obj*)param_1)->FUN_0090F450((unsigned short)_towupper(c)); c=FUN_0090E7B0(&local); }
 return param_1;
}

