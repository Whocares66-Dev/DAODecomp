struct PointPageTable { char unk0[0x14]; char** pages; };
struct PointRun {
    PointPageTable* table;
    unsigned count, start;
    int unkC, unk10, unk14;
};
struct Entry { float x, y, z, w; char rest[24]; };
struct Runs {
    char pad[0x1c];
    unsigned count;
    char pad20[8];
    PointRun** pages;
};
struct BoundsArray {
    Entry* entries;
    unsigned count;
    void FUN_009D5070(unsigned);
};
void FUN_009D5D20(PointRun*, float*, float*, float*, float*);
struct ScaleformState {
    char pad[0x168];
    BoundsArray bounds;
    void FUN_009D5140(Runs*, Entry*, unsigned);
};

// Updates bounds for the two indexed entries of each point run.
// FUNCTION: 0x009D5140
void ScaleformState::FUN_009D5140(Runs* runs, Entry* volatile flags, unsigned n)
{
    for (unsigned i = 0; i < runs->count; ++i) {
        PointRun* run = &runs->pages[i >> 6][i & 63];
        if (run->unkC >= 0) {
            Entry* e = &flags[run->unkC];
            if (*(unsigned char*)e & 0x50) {
                if (!bounds.count) {
                    bounds.FUN_009D5070(n);
                }
                e = &bounds.entries[run->unkC];
                FUN_009D5D20(run, &e->x, &e->y, &e->z, &e->w);
            }
        }
        if (run->unk10 >= 0) {
            Entry* e = &flags[run->unk10];
            if (*(unsigned char*)e & 0x50) {
                if (!bounds.count) {
                    bounds.FUN_009D5070(n);
                }
                e = &bounds.entries[run->unk10];
                FUN_009D5D20(run, &e->x, &e->y, &e->z, &e->w);
            }
        }
    }
}
