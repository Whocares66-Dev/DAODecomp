struct Entry { int unk0; short unk4; short unk6; int unk8; char unkC, unkD; short unkE; };
struct Unk009B3B70 {
    Entry entries[100];
    unsigned index;
    unsigned unk644;
    unsigned count;
    void FUN_009B3B70(short, char, int, int, char);
};
// Adds an entry to the bounded circular queue.
// FUNCTION: 0x009B3B70
void Unk009B3B70::FUN_009B3B70(short a, char b, int c, int d, char e) {
    if (count < 100) {
        entries[index].unk4 = a;
        entries[index].unkC = b;
        entries[index].unk0 = c;
        entries[index].unk8 = d;
        entries[index].unkD = e;
        ++index;
        if (index >= 100) index = 0;
        ++count;
    }
}
