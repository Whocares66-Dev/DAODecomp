struct Pair { float x, y; };
struct Entry { float x, y; int unk8; };
struct FUN_009F3600_this {
 unsigned count, capacity; int unk8; Entry** blocks;
 void FUN_009EDA30(unsigned);
 void FUN_009F3600(const Pair* value);
};
// Appends a pair of floats to an indexed block.
// FUNCTION: 0x009F3600
void FUN_009F3600_this::FUN_009F3600(const Pair* value) {
 Entry p; p.x = value->x; p.y = value->y; p.unk8 = -1;

 unsigned index = count >> 6;
 if (index >= capacity) FUN_009EDA30(index);
 Entry* entry = &blocks[index][count & 63];
 *entry = p;
 ++count;
}

