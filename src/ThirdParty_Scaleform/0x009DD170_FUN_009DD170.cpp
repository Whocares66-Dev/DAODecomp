struct Entry { int unk00; Entry* unk04; int pad[8]; };
struct Block { Entry entries[127]; Block* next; };
struct FUN_009DD170 {
    Block* unk00;
    Block* unk04;
    unsigned unk08;
    Entry* unk0C;
    Entry* Allocate();
};
namespace GMemory { void* __stdcall Alloc(unsigned); }
// Allocates an entry from the free list or the current block.
// FUNCTION: 0x009DD170
Entry* FUN_009DD170::Allocate() {
    Entry* p = unk0C;
    if (p) { unk0C = p->unk04; return p; }
    if (unk08 < 127) return &unk04->entries[unk08++];
    Block* b = (Block*)GMemory::Alloc(sizeof(Block));
    b->next = 0;
    if (unk04) unk04->next = b;
    else unk00 = b;
    unk04 = b;
    unk08 = 1;
    return &b->entries[0];
}
