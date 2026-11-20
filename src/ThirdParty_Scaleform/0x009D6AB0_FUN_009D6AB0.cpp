// Candidate for 0x009D6AB0 FUN_009D6AB0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Tiny12 {
    unsigned char b[4];
    unsigned short s[2];
    unsigned int d;
    Tiny12& operator=(const Tiny12& o);
};

// FUNCTION: 0x009D6AB0
Tiny12& Tiny12::operator=(const Tiny12& o)
{
    b[0] = o.b[0];
    b[1] = o.b[1];
    b[2] = o.b[2];
    b[3] = o.b[3];
    s[0] = o.s[0];
    s[1] = o.s[1];
    d = o.d;
    return *this;
}
