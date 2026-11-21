struct FeslData { char pad[0x40]; void FUN_0041F960(); };
struct FeslFields { int a0,a1,a2,a3,a4,a5,a6,a7; int error; int b0,b1,b2,b3,b4,b5,b6; void* FUN_00424460(unsigned char*, int); };


struct Logger; struct LoggerVtable { void* slots[5]; void (__cdecl *log)(Logger*, int, const char*, ...); }; struct Logger { LoggerVtable* vtable; };
extern Logger* DAT_00c1d9e8;
struct Result { char pad[0x20]; int error; };
struct Param { int id, state; char pad8[0x18]; int callback; int pad24; int fallback; char pad2c[0xc]; Result* result; char pad3c[0x1c]; int error; void FUN_00422640(FeslFields*); };
struct Handler { virtual void f0(); virtual void f1(FeslFields*, int); };
struct Owner { char pad[0x20]; unsigned count; int pad24; Handler* handler; Param* begin; Param* end; void FUN_00425060(Param*); void FUN_004250D0(); };
// Processes debug error overrides for pending records.
// FUNCTION: 0x004250D0
void Owner::FUN_004250D0() {
    unsigned n = end - begin;
    for (unsigned i = 0; i < n; ++i) {
        if (count <= 0) break;
        Param* p = &begin[i];
        if (p->state && p->error && p->error != -102) {
            --count;
            if (p->result) {
                DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "TID %i --- returning debug error override, err=%i\n", p->id, p->error);
                p->result->error = p->error;
                p->state = 2;
                return;
            }
            if (p->callback ? 1 : p->fallback) {
                struct Buffer { int a0; int a1; int a2; int a3; int a4; int a5; int a6; int a7; int a8; int a9; int a10; int a11; int a12; int a13; int a14; int a15; int a16; int a17; int a18; int a19; int a20; int a21; int a22; int a23; int a24; int a25; int a26; int a27; int a28; int a29; int a30; int a31; int a32; int a33; int a34; int a35; int a36; int a37; int a38; int a39; int a40; int a41; int a42; int a43; int a44; int a45; int a46; int a47; int a48; int a49; int a50; int a51; int a52; int a53; int a54; int a55; int a56; int a57; int a58; int a59; int a60; int a61; int a62; int a63; } buffer;
                FeslFields fields;
                fields.FUN_00424460((unsigned char*)&buffer, 256);
                DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "TID %i --- returning debug error override, err=%i\n", p->id, p->error);
                handler->f1(&fields, p->id);
                fields.error = p->error;
                p->FUN_00422640(&fields);
                ((FeslData*)&fields)->FUN_0041F960();
            } else {
                DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "TID %i --- ignoring debug error override, err=%i\n", p->id, p->error);
            }
            FUN_00425060(p);
        }
    }
}



