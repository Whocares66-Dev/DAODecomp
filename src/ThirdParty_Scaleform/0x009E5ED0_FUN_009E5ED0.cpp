struct Pair { unsigned a, b; };
struct Storage { unsigned count; unsigned capacity; int pad08; Pair** blocks; void FUN_009D7930(unsigned); void Insert(Pair*); };
// Stores a two-word value in a 64-entry block.
// FUNCTION: 0x009E5ED0
void Storage::Insert(Pair* value) {
    unsigned block = count >> 6;
    if (block >= capacity) FUN_009D7930(block);
    blocks[block][count & 63] = *value;
    ++count;
}
