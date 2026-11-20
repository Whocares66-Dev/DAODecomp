struct Pair { float x, y; };
struct ArrayData { unsigned count, capacity, unk8; Pair** pages; void FUN_00947070(unsigned); };
struct SourceArray { int pad[5]; Pair** pages; };
struct Source { SourceArray* array; unsigned count, index; };
// Copies the current source pair into the destination array and advances both counts.
// FUNCTION: 0x009D60D0
void __fastcall FUN_009D60D0(int* self) {
    Source* source = (Source*)self[12];
    if (source && source->count > 1) {
        Pair value;
        value.x = source->array->pages[source->index >> 8][source->index & 255].x;
        value.y = source->array->pages[source->index >> 8][source->index & 255].y;
        ArrayData* dest = (ArrayData*)(self + 2);
        unsigned page = dest->count >> 8;
        if (page >= dest->capacity) dest->FUN_00947070(page);
        dest->pages[page][dest->count & 255] = value;
        ++dest->count;
        ++((Source*)self[12])->count;
    }
}


