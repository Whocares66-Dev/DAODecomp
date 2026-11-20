struct Inner { int pad[4]; int value; };
struct Outer { int pad; Inner* inner; };

// FUNCTION: 0x009E37A0
int FUN_009E37A0(Outer* param_1)
{
    Inner* p = param_1->inner;
    if (p != 0)
        return p->value;
    return 0;
}
