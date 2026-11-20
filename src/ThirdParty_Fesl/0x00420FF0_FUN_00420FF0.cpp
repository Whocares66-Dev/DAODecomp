struct Sub {
    unsigned a, b, c, d, e, f;
};
struct Record {
    int count;
    unsigned arg1;
    unsigned arg8;
    int pad0C[4];
    Sub sub;
    int pad34[6];
};
struct FUN_00420FF0 {
    union { int count; Record records[10]; };
    bool Add(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f, unsigned g, unsigned h);
};
// FUNCTION: 0x00420FF0
bool FUN_00420FF0::Add(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f, unsigned g, unsigned h) {
    if (count == -1) {
        count = 0;
    } else if (count < 10) {
    } else {
        return false;
    }
    records[count].arg1 = a;
    int i = count;
    records[i].sub.a = b;
    Sub* s = &records[i].sub;
    s->b = c;
    s->c = d;
    s->d = e;
    s->e = f;
    s->f = g;
    records[count].arg8 = h;
    ++count;
    return true;
}
