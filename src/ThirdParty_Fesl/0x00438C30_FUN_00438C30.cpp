class FeslTagOwner { public: bool IsDwordSet_0x20(); unsigned GetDword_0x20(); };
class FeslChunkFlag { int data[3]; public: FeslChunkFlag(FeslTagOwner*); bool FUN_00426790(void*); };
struct FeslRecord { int data[38]; };
FeslRecord* __fastcall FUN_004221B0(FeslRecord*);
struct FUN_00437470 { int data[24]; FUN_00437470(const FeslRecord&); };
struct Allocator { void* FUN_0041CE80(unsigned, int); };
struct Value { Value(const FUN_00437470&); };
struct Node { Node* next; Node* prev; Value data; };
struct FeslObject { void FUN_00437B90(int,int); };
typedef void (FeslObject::*Callback)(int,int);
struct FeslContainer { void FUN_00437E20(Callback,int,int); };
struct Service { int FUN_00437650(int); char pad[0xa0]; FeslContainer container; };
struct Manager { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual Service* get(); };
extern Manager* DAT_00C1D9E4;
class FeslObjectImpl { char pad[0x80]; Node list; public: void FUN_00438C30(FeslTagOwner*, int); };
// Reads records into the list and invokes the registered callback.
// FUNCTION: 0x00438C30
void FeslObjectImpl::FUN_00438C30(FeslTagOwner* owner, int unused) {
 unsigned code;
 if (!owner->IsDwordSet_0x20()) {
  FeslChunkFlag flag(owner);
  FeslRecord record;
  FUN_004221B0(&record);
  if (flag.FUN_00426790(&record)) {
   do {
    FUN_00437470 value(record);
    Node* head = &list;
    Allocator* allocator = (Allocator*)&head->data;
    Node* node = (Node*)allocator->FUN_0041CE80(0x68,0);
    if (&node->data) node->data.Value::Value(value);
    node->next = head;
    node->prev = head->prev;
    head->prev->next = node;
    head->prev = node;
   } while (flag.FUN_00426790(&record));
  }
  Service* service = DAT_00C1D9E4->get();
  code = service->FUN_00437650(0);
  Service* notify = DAT_00C1D9E4->get();
  notify->container.FUN_00437E20(&FeslObject::FUN_00437B90,(int)this,code);
 } else {
  unsigned v = owner->GetDword_0x20();
  Service* service = DAT_00C1D9E4->get();
  code = service->FUN_00437650(v);
  Service* notify = DAT_00C1D9E4->get();
  notify->container.FUN_00437E20(&FeslObject::FUN_00437B90,(int)this,code);
 }

}


