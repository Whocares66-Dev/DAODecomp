void __cdecl FUN_009E15D0(int,int,int,int,int,int,int,int,int);
// FUNCTION: 0x00979100
void __stdcall ResampleImage(int a1,int a2,int a3,int a4,int a5,int a6,int a7,int a8,int mode)
{
    switch (mode) {
    case 0: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,0); break;
    case 1: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,1); break;
    case 2: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,2); break;
    case 3: FUN_009E15D0(a1,a2,a3,a4,a5,a6,a7,a8,3); break;
    }
}
