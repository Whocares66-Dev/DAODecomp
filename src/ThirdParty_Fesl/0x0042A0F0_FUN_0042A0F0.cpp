#include <string.h>
struct Part { int a,b,c,d,e,f; __forceinline void init() { a=0; b=0; memset(&c, 0, 16); } };
struct Record { int first, early; char flag; char pad[15]; Part p,q; int last; };
struct FUN_0042A0F0 { int unk00; Record records[10]; FUN_0042A0F0(); };
// Initializes ten records and sets the initial index to -1.
// FUNCTION: 0x0042A0F0
FUN_0042A0F0::FUN_0042A0F0() {
    Record* r = records; int count = 9;
    do {
        r->p.init(); r->q.init();
        r->first=0; r->flag=0; r->early=0; r->last=0;
        ++r; --count;
    } while (count>=0);
    unk00=-1;
}

