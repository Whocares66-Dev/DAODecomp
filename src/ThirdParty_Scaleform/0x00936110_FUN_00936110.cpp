// Candidate for 0x00936110 FUN_00936110. Check: python tools/daocheck.py <this file>

// Stand-in for the container at +0xb4: data pointer at +0, count at +4. Entries are 12 bytes.
class EntryList {
public:
    char* data;   // +0
    int count;    // +4
    void FUN_00934B50(int index);
};

// Stand-in owner; the list sits at +0xb4.
class Owner {
public:
    char pad0[0xb4];
    EntryList list;
    void FUN_00936110(unsigned param1, int* param2);
};

// FUNCTION: 0x00936110
void Owner::FUN_00936110(unsigned param1, int* param2)
{
    int* p = param2;
    int n = *p;
    if (0 < n) {
        unsigned count = list.count;
        for (; count > 0 && n >= 0; n = n - 1) {
            unsigned* e = (unsigned*)(list.data + count * 12 - 12);
            unsigned start = e[1];
            if (param1 >= start) {
                unsigned char* name = (unsigned char*)e[0];
                unsigned len = (unsigned)name[1] | ((unsigned)name[2] << 8);
                if (param1 < len + start) {
                    return;
                }
            }
            *p = *p - 1;
            list.FUN_00934B50(list.count - 1);
            count = list.count;
        }
    }
}
