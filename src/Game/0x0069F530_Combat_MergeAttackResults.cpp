#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class Combat { public: static int __stdcall MergeAttackResults(int a, int b); };
// FUNCTION: 0x0069F530
int __stdcall Combat::MergeAttackResults(int a, int b) {
int r=0; if(a==2)a=1; if(b==2)b=1; else if(b==0) r=a; if(b!=0) { if(a==0) r=b; else { if(a==1) { if(b==1 || b==3) r=1; else _ReadWriteBarrier(); } else if(a==3) { if(b==1) r=1; else if(b==3) r=a; } else if(a==4) r=1; } } return r;
}
