struct Inner90A570 { int pad0[8]; unsigned char flag20; };
struct Outer90A570 { int pad0[6]; Inner90A570* field18; };
// FUNCTION: 0x0090A570
void FUN_0090A570(Outer90A570* p)
{
    p->field18->flag20 = 1;
}
