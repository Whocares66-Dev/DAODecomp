struct PageTable {
    unsigned int size;
    int count;
    unsigned int capacity;
    unsigned int** pages;
    int growBy;

    void FUN_009F1100(unsigned int index);
};

struct Pair { short a, b; };
struct Run {int unk0; int cnt; };

struct RunList {
    int unk0;
    unsigned int n;
    int unk8;
    int unkC;
    Run** runs;
    int unk14;
    PageTable table;

    short* FUN_009F1470(int a, int b);
};

// Pushes the (a,b) pair onto the table unless it equals the last one, and bumps the newest run's counter.
// FUNCTION: 0x009F1470
short* RunList::FUN_009F1470(int a, int b)
{
    Pair pr;
    unsigned int last = table.size - 1;
    short* p = (short*)((char*)table.pages[last >> 6] + (last & 0x3f) * 4);
    pr.a = (short)a;
    pr.b = (short)b;
    if ((short)a != p[0] || (short)b != p[1]) {
        PageTable* t = &table;
        unsigned int page = t->size >> 6;
        if (page >= (unsigned int)t->count)
            t->FUN_009F1100(page);
        t->pages[page][t->size & 0x3f] = *(unsigned int*)&pr;
        t->size++;
        unsigned int i = n - 1;
        Run* r = runs[i >> 6];
        i &= 0x3f;
        r[i].cnt++;
        p = (short*)&r[i].cnt;
    }
    return p;
}
