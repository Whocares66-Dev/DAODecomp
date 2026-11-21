struct Table;
void __fastcall FUN_00924950(int*);
void __fastcall FUN_00993AD0(Table**);
struct Obj;
typedef void (__fastcall *Release)(Obj*, int);
struct Ops { void* unk0; Release release; };
struct Obj { int unk0, unk4; Ops* ops; };
struct Owner { void FUN_009B0530(void*); };
struct State {
 Owner* owner;
 char pad4[0x10];
 int* unk14;
 char pad18[0x14];
 Obj* unk2C;
 char pad30[0x2C];
 Obj* unk5C;
 char pad60[0x1C];
 Obj* unk7C;
 char pad80[0x3C];
 Table* unkBC;
 char padC0[0xC];
 int* unkCC;
 char padD0[0x4];
 int* unkD4;
 char padD8[0x14];
 Obj* unkEC;
 char padF0[0x2C];
 Obj* unk11C;
 char pad120[0x1C];
 Obj* unk13C;
 char pad140[0x40];
 int* unk180;
 char pad184[0x14];
 Obj* unk198;
 char pad19C[0x2C];
 Obj* unk1C8;
 char pad1CC[0x1C];
 Obj* unk1E8;
 char pad1EC[0x40];
 int* unk22C;
 char pad230[0x14];
 Obj* unk244;
 char pad248[0x2C];
 Obj* unk274;
 char pad278[0x1C];
 Obj* unk294;
 char pad298[0x268];
 int* unk500;
 char pad504[0x428];
 void* unk92C;
};
// Releases owned resources.
// FUNCTION: 0x00994770
void __fastcall FUN_00994770(State* p) {
 if (p->unk92C) ((Owner*)((char*)p->owner+0xec))->FUN_009B0530(p->unk92C);
 if (p->unk500) FUN_00924950(p->unk500);
 { Obj* q = p->unk294; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unk274; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unk244; if (q) q->ops->release(q, 0); }
 if (p->unk22C) FUN_00924950(p->unk22C);
 { Obj* q = p->unk1E8; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unk1C8; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unk198; if (q) q->ops->release(q, 0); }
 if (p->unk180) FUN_00924950(p->unk180);
 { Obj* q = p->unk13C; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unk11C; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unkEC; if (q) q->ops->release(q, 0); }
 if (p->unkD4) FUN_00924950(p->unkD4);
 if (p->unkCC) FUN_00924950(p->unkCC);
 FUN_00993AD0(&p->unkBC);
 { Obj* q = p->unk7C; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unk5C; if (q) q->ops->release(q, 0); }
 { Obj* q = p->unk2C; if (q) q->ops->release(q, 0); }
 if (p->unk14) FUN_00924950(p->unk14);
}
