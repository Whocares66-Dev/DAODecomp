struct Ref { int pad[3]; int count; };
struct Inner { int pad[4]; Ref* at10; int pad2[41]; Ref* atB8; };
struct Param { int pad[30]; Inner* inner; };
struct Owner { unsigned char flag; int pad[29]; Inner* inner; void* Run(void**, Param*, int); };
void __stdcall FUN_009835B0(void*, void*, int, int);

// FUNCTION: 0x009839C0
void* Owner::Run(void** out, Param* p, int mode) {
    if (!flag) {
        Ref* r;
        if (mode - 1U <= 5)
            r = p->inner->at10;
        else
            r = p->inner->atB8;
        *out = r;
        ++r->count;
        return out;
    }
    FUN_009835B0(out, p, -1, 0);
    return out;
}
