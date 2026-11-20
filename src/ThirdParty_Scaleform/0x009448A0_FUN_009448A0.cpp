namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct Block { Block* next; unsigned int size; };
struct State { Block* first; Block* current; unsigned short remaining; unsigned short capacity; };
// Allocates a region from the current block, extending the block chain when needed.
// FUNCTION: 0x009448A0
void* __fastcall FUN_009448A0(State* self, void*, unsigned int amount, unsigned int size)
{
    unsigned int avail = self->remaining;
    unsigned int used = size;
    if (self->current && avail >= amount) {
        used = amount;
    } else {
        avail = self->capacity;
        if (size > avail) avail = size;
        Block* block = (Block*)GMemory::Alloc(avail + 8);
        block->next = 0;
        block->size = avail;
        if (self->current) {
            self->current->next = block;
            self->current->size -= self->remaining;
        }
        self->current = block;
        if (!self->first) self->first = block;
    }
    Block* block = self->current;
    char* result = (char*)block + (block->size - avail) + 8;
    self->remaining = (unsigned short)(avail - used);
    return result;
}

