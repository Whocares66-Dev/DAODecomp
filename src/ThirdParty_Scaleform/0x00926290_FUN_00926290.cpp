template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned count);
};

struct GASValue {
    unsigned char type;
    int unk4[3];
};

struct Block {
    GASValue values[32];
    Block* next;
};

typedef struct {
    GASValue* current;
    GASValue* begin;
    GASValue* end;
    GASValue* previous;
    GArrayDataBase<Block*> blocks;
    Block* freeBlocks;
} Context;

// Recycles the empty stack page or clears the first value when the last page is empty.
// FUNCTION: 0x00926290
void __fastcall FUN_00926290(Context* p) {
    if (p->blocks.size > 1) {
        unsigned count = static_cast<unsigned>(*reinterpret_cast<const unsigned __int64*>(&p->blocks.size));
        Block* block = p->blocks.data[count - 1];
        block->next = p->freeBlocks;
        p->freeBlocks = block;

        GArrayDataBase<Block*>* array = &p->blocks;
        array->Resize(array->size - 1);
        p->begin = array->data[array->size - 1]->values;
        p->end = p->begin + 32;
        p->current = p->end - 1;

        unsigned n = static_cast<volatile unsigned&>(p->blocks.size);
        if (n > 1)
            p->previous = p->blocks.data[n - 2]->values + 31;
        else
            p->previous = p->begin;
    } else {
        ++p->current;
        if (p->current)
            p->current->type = 0;
    }
}
