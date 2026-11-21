struct FeslObject { int pad0[7]; int unk1C, unk20, unk24, unk28; };
struct Key { unsigned a,b,c,d,e,f; };
struct Item { unsigned id; int state; int pad8[6]; Key key; int pad38; unsigned unk3C; int pad40[6]; int unk58; };
struct FUN_00420FF0 { bool Add(unsigned,Key,unsigned); };
struct Service { virtual void f0(); virtual void f1(FeslObject*,unsigned); virtual void f2(); virtual void f3(); virtual void f4(); virtual int f5(int,FeslObject*); virtual int f6(FeslObject*,int,int); };
struct Provider { virtual void f0(); virtual int f1(); };
struct FactoryTable { int pad[9]; int (__thiscall *f9)(void*,FeslObject*,int); }; struct Factory { FactoryTable* table; };
extern Factory* FUN_00425C00();
extern int DAT_00C1D9E4;
struct FeslOwner {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(FeslObject*);
 char pad4[0x1c]; int count; int pad24; Service* service; char pad2C[0x3394]; Provider* provider; char pad33C4[0x10]; FUN_00420FF0 queue;
 Item* FUN_0042FC80(); void FUN_004209F0(Item*,unsigned); int FUN_0042FB90(FeslObject*,int);
 void FUN_004305B0(FeslObject*,Key*,unsigned,unsigned);
};
// Starts an outbound transaction or reports an error.
// FUNCTION: 0x004305B0
void FeslOwner::FUN_004305B0(FeslObject* obj,Key* key,unsigned arg,unsigned delay) {
 if (!key->a && !key->c) { f3(obj); return; }
 if (obj->unk20) { queue.Add(-103,*key,arg); return; }
 int version = obj->unk28; if (version != provider->f1()) { queue.Add(-105,*key,arg); return; }
 Item* item=FUN_0042FC80();
 FUN_004209F0(item,delay);
 item->key=*key;
 item->unk3C=arg;
 item->state=1;
 service->f1(obj,item->id);
 obj->unk24=item->id;
 obj->unk1C=service->f6(obj,1,0);
 Factory* factory=FUN_00425C00();
 int (__thiscall **fn)(void*,FeslObject*,int) = &factory->table->f9; item->unk58=(*fn)(factory,obj,service->f5(DAT_00C1D9E4,obj));
 if (!item->unk58 ? FUN_0042FB90(obj,(int)"->N") : (++count,0)) queue.Add(-111,*key,arg);
}

