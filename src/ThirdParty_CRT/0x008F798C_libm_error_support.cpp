// best attempt, score 4 (0 = match), openai:gpt-6.1-terra: Score 4: all instructions and the 13-entry jump table match byte-for-byte; checker incorrectly reports size 688 vs 634 because original function extent excludes its trailing switch table, while candidate extent includes it. Full listing confirms identical through +0x2af. All call/data names pass. Checker size bug prevents MATCH.
// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
struct _exception { int type; char *name; double arg1, arg2, retval; };
extern int __cdecl _matherr(_exception*);
extern int* __cdecl _errno();
extern void* __cdecl _decode_pointer(void*);
extern int DAT_00C3F908;
extern void* DAT_00C4C978;
typedef int (__cdecl *MathErr)(_exception*);
#define RANGE(n,t) { e.type=t; e.name=(char*)n; e.arg1=*a; e.arg2=*b; e.retval=*r; if (!handler(&e)) *_errno()=34; *r=e.retval; break; }
#define UNDER(n) { e.type=4; e.name=(char*)n; e.arg1=*a; e.arg2=*b; e.retval=*r; handler(&e); *r=e.retval; break; }
#define DOMAIN(n) { e.type=1; e.name=(char*)n; e.arg1=*a; e.arg2=*b; e.retval=*r; if (!handler(&e)) *_errno()=33; *r=e.retval; break; }
#define COPYDOMAIN(n) { e.name=(char*)n; *r=*a; e.type=1; e.arg1=*a; e.arg2=*b; e.retval=*r; if (!handler(&e)) *_errno()=33; *r=e.retval; break; }
#define TRIG(n) { e.name=(char*)n; *r=*a*z.d; e.type=1; e.arg1=*a; e.arg2=*b; e.retval=*r; if (!handler(&e)) *_errno()=33; *r=e.retval; break; }
// FUNCTION: 0x008F798C
void __cdecl __libm_error_support(double *a, double *b, double *r, int code) {
    _exception e;
    union { double d; unsigned char c[8]; } z;
    z.c[0]=0; z.c[1]=0; z.c[2]=0; z.c[3]=0; z.c[4]=0; z.c[5]=0; z.c[6]=0; z.c[7]=0;
    MathErr handler = DAT_00C3F908 ? (MathErr)_decode_pointer(DAT_00C4C978) : _matherr;
    switch(code) {
    case 2: RANGE("log",2)
    case 3: DOMAIN("log")
    case 8: RANGE("log10",2)
    case 9: DOMAIN("log10")
    case 14: RANGE("exp",3)
    case 15: UNDER("exp")
    case 24: RANGE("pow",3)
    case 25: UNDER("pow")
    case 26: *r=1.0; break;
    case 27: RANGE("pow",2)
    case 28: DOMAIN("pow")
    case 29: COPYDOMAIN("pow")
    case 58: DOMAIN("acos")
    case 61: DOMAIN("asin")
    case 166: RANGE("exp10",3)
    case 1000: COPYDOMAIN("log")
    case 1001: COPYDOMAIN("log10")
    case 1002: COPYDOMAIN("exp")
    case 1003: COPYDOMAIN("atan")
    case 1004: COPYDOMAIN("ceil")
    case 1005: COPYDOMAIN("floor")
    case 1006: DOMAIN("pow")
    case 1007: COPYDOMAIN("modf")
    case 1008: DOMAIN("acos")
    case 1009: DOMAIN("asin")
    case 1010: TRIG("sin")
    case 1011: TRIG("cos")
    case 1012: TRIG("tan")
    }
}
