namespace GMemory { void* __stdcall Alloc(unsigned int); }
template<class T> class GArrayDataBase { public: T* data; unsigned size; unsigned capacity; void Resize(unsigned); __forceinline void PushBack(T p) { unsigned n = size + 1; Resize(n); data[n - 1] = p; } };
struct Block { char data[0x200]; Block* next; };
struct State { char* current; char* start; char* end; char* previous; GArrayDataBase<Block*> blocks; Block* freeBlocks; };
// Allocates or reuses a block and records it in the block array.
// FUNCTION: 0x00925520
void __fastcall FUN_00925520(State* s) {
    Block* block = s->freeBlocks;
    if (block) s->freeBlocks = block->next;
    else block = (Block*)GMemory::Alloc(0x204);
    if (block) {
        s->blocks.PushBack(block);
        char* oldEnd = s->end;
        char* newEnd = (char*)block + 0x200;
        s->start = (char*)block;
        s->previous = oldEnd - 0x10;
        s->end = newEnd;
        s->current = (char*)block;
    } else s->current -= 0x10;
}

