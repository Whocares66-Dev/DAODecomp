extern int DAT_00B39F58;
struct Out { int a,b,c,d,e; };
struct X { Out Init(int, int, int); };
// FUNCTION: 0x004E15D0
Out X::Init(int, int, int) { Out o; o.a = DAT_00B39F58; o.c=0; o.d=0; o.e=0; return o; }
