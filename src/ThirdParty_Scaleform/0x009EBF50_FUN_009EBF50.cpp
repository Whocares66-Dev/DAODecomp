// Appends the three 16-bit fields of every 12-byte entry of this table to a 16-bit vector.
// Stand-in class for the object at ecx (the class is not known from the exe yet).

struct Entry12 {
    unsigned short a;
    unsigned short pad2;
    unsigned short b;
    unsigned short pad6;
    unsigned short c;
    unsigned short pad10;
};

struct U16Vec {
    unsigned short* data;
    int size;
    void FUN_009D1820(unsigned int n);
};

struct Dest {
    char pad0[0x14];
    U16Vec vec;
};

class Owner {
public:
    char pad0[0x70];
    unsigned int count;
    char pad74[8];
    Entry12** chunks;
    void FUN_009EBDC0(void* p);
    void Fill(void* p1, Dest* out);
};

// FUNCTION: 0x009EBF50
void Owner::Fill(void* p1, Dest* out) {
    unsigned int i = 0;
    if (count > i) {
        U16Vec* v = &out->vec;
        do {
            Entry12* chunk = chunks[i >> 6];
            Entry12* e = &chunk[i & 0x3f];
            unsigned short c = e->c;
            unsigned short b = e->b;
            unsigned short a = e->a;
            unsigned int n = v->size + 1;
            v->FUN_009D1820(n);
            v->data[n - 1] = a;
            n = v->size + 1;
            v->FUN_009D1820(n);
            v->data[n - 1] = b;
            n = v->size + 1;
            v->FUN_009D1820(n);
            i = i + 1;
            v->data[n - 1] = c;
        } while (i < count);
    }
    FUN_009EBDC0(p1);
}
