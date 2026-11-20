// Finds the element whose key (+0x30) equals the argument and returns its first dword, else 0.
// Candidate for 0x008BC8C0 FUN_008BC8C0. Check: python tools/daocheck.py <this file>

struct Shape30 {
    void* first;
    char pad4[0x2c];
    int key;
};

struct Owner {
    char pad0[0x50];
    Shape30** begin;
    Shape30** end;
};

struct Holder {
    Owner* owner;
    void* FUN_008BC8C0(int key);
};

// FUNCTION: 0x008BC8C0
void* Holder::FUN_008BC8C0(int key)
{
    void* result = 0;
    int want = key;
    Owner* o = owner;
    if (o != 0 && want != 0) {
        unsigned i = 0;
        if (i < (unsigned)(o->end - o->begin)) {
            
            Shape30** p = (Shape30** volatile&)o->begin;
            do {
                Shape30* e = *p;
                if (e->key == want) {
                    result = e->first;
                    break;
                }
                ++i;
                ++p;

            } while (i < (unsigned)(((int)(Shape30** volatile&)o->end - (int)o->begin) >> 2));
        }
    }
    return result;
}










