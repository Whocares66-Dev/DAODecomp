class FUN_00917220 { public: char* current; unsigned remaining; void* FUN_00917640(unsigned size); };
struct Context { char pad[0x28]; struct Allocator* allocator; };
struct Allocator { char pad[0x10]; FUN_00917220 pool; };
struct Block { int a, b, c, init, d, e, f; };
int** __fastcall FUN_0090F280(int** p);

// Allocates and initializes a 28-byte block from the context's pool.
// FUNCTION: 0x00912F70
Block* __fastcall FUN_00912F70(Context* context) {
    FUN_00917220* pool = &context->allocator->pool;
    unsigned remaining = pool->remaining;
    Block* p;
    if (remaining >= 0x1c) {
        p = (Block*)pool->current;
        pool->current += 0x1c;
        pool->remaining = remaining - 0x1c;
    } else {
        p = (Block*)pool->FUN_00917640(0x1c);
    }
    if (p) {
        p->a = 0; p->b = 0; p->c = 0;
        FUN_0090F280((int**)&p->init);
        p->d = 0; p->e = 0; p->f = 0;
        return p;
    }
    return 0;
}
