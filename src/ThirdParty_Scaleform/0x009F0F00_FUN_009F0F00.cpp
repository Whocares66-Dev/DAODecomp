struct Entry { unsigned start, count; };
struct Point { short x, y; };
struct Data { int unk0; unsigned count; int unk8, unkC; Entry** entries; int unk14, unk18, unk1C, unk20; Point** points; };
// Removes a duplicate closing point from each qualifying entry.
// FUNCTION: 0x009F0F00
void __fastcall FUN_009F0F00(Data* data) {
    unsigned i = 0;
    while (i < data->count) {
        Entry* entry = &data->entries[i >> 6][i & 63];
        unsigned count = entry->count;
        if (count > 2) {
            unsigned start = entry->start;
            
            Point* first = &data->points[start >> 6][start & 63];
            unsigned end = start + count - 1;
            Point* last = &data->points[end >> 6][end & 63];
            if (first->x == last->x && first->y == last->y)
                entry->count = count - 1;
        }
        ++i;
    }
}

