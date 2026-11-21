struct FeslFields { int a0,a1,a2,a3,a4,a5,a6,a7; int unk20; int b0,b1,b2,b3,b4,b5,b6; void* FUN_00424460(unsigned char*, int); };
struct Param { void FUN_00422640(FeslFields*); int unk00; int unk04; char pad08[0x18]; int unk20; int unk24; int unk28; char pad2c[0xc]; struct Result* unk38; };
struct Result { char pad[0x20]; int unk20; };
struct LogVTable { void* pad[5]; void (__cdecl *log)(void*, int, const char*, ...); };
struct Log { LogVTable* vtable; };
extern Log* DAT_00C1D9E8;
struct FeslHandler { virtual void f0(); virtual void f1(FeslFields*, int); };
struct Owner { char pad[0x28]; FeslHandler* unk28; void FUN_00425060(Param*); void FUN_00429F00(Param*, int); };

void __fastcall FUN_0041F960(FeslFields*);
// Handles a request timeout and dispatches its callback if present.
// FUNCTION: 0x00429F00
void Owner::FUN_00429F00(Param* p, int value) {
    if (p) {
        if (p->unk38) {
            DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0, "TID %i --- timeout of Block request\n", p->unk00);
            p->unk38->unk20 = value;
            p->unk04 = 2;
            return;
        }
        if (p->unk20 ? 1 : p->unk28) {
            FeslFields fields;
            struct Buffer { int v0; int v1; int v2; int v3; int v4; int v5; int v6; int v7; int v8; int v9; int v10; int v11; int v12; int v13; int v14; int v15; int v16; int v17; int v18; int v19; int v20; int v21; int v22; int v23; int v24; int v25; int v26; int v27; int v28; int v29; int v30; int v31; int v32; int v33; int v34; int v35; int v36; int v37; int v38; int v39; int v40; int v41; int v42; int v43; int v44; int v45; int v46; int v47; int v48; int v49; int v50; int v51; int v52; int v53; int v54; int v55; int v56; int v57; int v58; int v59; int v60; int v61; int v62; int v63; } buffer;
            fields.FUN_00424460((unsigned char*)&buffer, 0x100);
            DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0, "TID %i --- timeout of Nonblock request\n", p->unk00);
            unk28->f1(&fields, p->unk00);
            fields.unk20 = value;
            p->FUN_00422640(&fields);
            FUN_0041F960(&fields);
            FUN_00425060(p);
            return;
        }
        DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0, "TID %i --- ignored timeout\n", p->unk00);
        FUN_00425060(p);
    }
}


