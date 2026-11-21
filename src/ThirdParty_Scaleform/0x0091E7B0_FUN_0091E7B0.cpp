// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00917640 empty library name cannot be declared truthfully because the packet identifies the previously matched member FUN_00917220::FUN_00917640; checker rejects that exact member despite 0 differing bytes. Score 4, reference at +0x24; conditional layout and ordered initialization produced identical instructions.
struct FUN_00917220 {
    unsigned char* current;
    unsigned remaining;
    void* FUN_00917640(unsigned);
};
struct Record { volatile unsigned a,b,c,d,e,f,g,h,i; };
struct State {
    char pad0[0x28];
    struct ArenaOwner { char pad[0x10]; FUN_00917220 arena; } *owner;
    char pad2c[0x294];
    unsigned c0,c4,c8,cc,d0,d4,d8,dc;
};
// Allocates a record and transfers the pending fields into it.
// FUNCTION: 0x0091E7B0
Record* __fastcall FUN_0091E7B0(State* s) {
    FUN_00917220* a = &s->owner->arena;
    Record* p;
    if (a->remaining >= 0x24) {
        p = (Record*)a->current;
        a->current += 0x24;
        a->remaining -= 0x24;
    } else p = (Record*)a->FUN_00917640(0x24);
    if (p) {
    p->a=0; p->b=0; p->c=0; p->d=0; p->e=0; p->f=0; p->g=0; p->h=0; p->i=0;
    p->d=s->c0; p->f=s->d0; p->c=s->c8; p->g=s->dc; p->e=s->c4; p->h=s->d4;
    s->c0=0; s->c4=0; s->c8=0; s->d0=0; s->d4=0; s->dc=0;
    return p;
    }
    return 0;
}



