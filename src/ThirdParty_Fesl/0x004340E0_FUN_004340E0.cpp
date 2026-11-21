typedef void (__thiscall *Callback)(void*);
void __fastcall FUN_00437B70(void*, void*);
void __fastcall FUN_00437B80(void*, void*);


struct Item { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual int v10(); virtual void v11(); virtual int v12(); void FUN_00437B80(); };
struct List { int unk0; Item** first; Item** last; char pad[0x38-12]; Item* unk38; int unk3C; };
struct FUN_00433B10_Class { virtual void v0(); virtual void v1(int, int); char pad[0x30-4]; List list; List* unk70; int unk74; int unk78; void FUN_00433B10(int,int,int,char*); };
struct Collection { int data[16]; void FUN_00433210(Callback); unsigned FUN_00433250(); };
struct Manager { char pad[0x48]; Collection list; };
extern Manager* DAT_00C1DA20;
struct FUN_004340E0_Class { int unk0; FUN_00433B10_Class* unk4; void FUN_004340E0(int); };
// Updates the state after checking the pending items.
// FUNCTION: 0x004340E0
void FUN_004340E0_Class::FUN_004340E0(int unused) {
 unk4->unk78=1;
 DAT_00C1DA20->list.FUN_00433210((Callback)FUN_00437B70);
 Collection* list=&DAT_00C1DA20->list;
 bool ok=true;
 unsigned i=0;
 while (ok && i < list->FUN_00433250()) {
  Item* p=((Item**)list->data[1])[i];
  int state=p->v10();
  if (state==5) { FUN_00433B10_Class* target=unk4; int value=p->v12(); target->FUN_00433B10(value,3,5,""); return; }
  ok=state==0 || state==3;
  ++i;

 }
 if (ok) {
  unk4->unk78=2;
  FUN_00433B10_Class* owner=unk4; List* l=owner->unk70 ? owner->unk70 : &owner->list;
  Item** p=l->first; Item** end=l->last; ++l->unk3C; while (p!=end) { if (*p) (*p)->FUN_00437B80(); ++p; } if (l->unk38) l->unk38->FUN_00437B80(); --l->unk3C;
  unk4->v1(0x11,0);
 }
}



