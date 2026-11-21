struct Stub { bool IsDwordSet_0x20(); unsigned GetDword_0x20(); };
struct ExceptionIterator { Stub* owner; int index; bool FUN_004223B0(char*, int, int*); };
bool __fastcall FUN_004223B0(ExceptionIterator*, void*, char*, int, int*);
struct Achievement { int name[8]; int low, high, valid, unk2c, count; int date[3]; Achievement(); };
struct FeslIterator { Stub* owner; int index; FeslIterator(Stub*); bool FUN_004263A0(Achievement*); };
namespace Fesl { struct FeslDateTime { FeslDateTime(); }; struct Allocator { static Allocator* GetInstance(); virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void Free(void*,int); }; }
struct Node;
struct Tree { char pad[12]; Node* head; char pad10[0x4cc]; Tree* FUN_00439420() throw(); unsigned* FUN_0043BF50(unsigned*); void FUN_00438600(Node*) throw(); };
struct Result { char pad[0x44]; int count; };
struct Handler { virtual void Destroy(int); virtual void unused(); virtual Result* Get(const char*); };
struct FUN_00437650_context { int FUN_00437650(int); };
struct Service { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual FUN_00437650_context* Get(); };
extern Service* DAT_00C1D9E4;
int FUN_0041E7B0(int,int,int);

typedef void (__thiscall *Callback)(void*, int, int, int);
struct FUN_004380E0_context { void FUN_004380E0(Callback,int,int,int); };
void FUN_00437BA0();
struct Context { char pad[0xa0]; FUN_004380E0_context callbacks; void FUN_0043C940(Stub*,Handler*); };
struct LocalTree { virtual void unused(); Tree tree; LocalTree() throw() { tree.FUN_00439420(); } ~LocalTree() throw() { tree.FUN_00438600(tree.head); } };
// Reads achievement values and dispatches the resulting status.
// FUNCTION: 0x0043C940
void Context::FUN_0043C940(Stub* input, Handler* handler) {
 struct { int data[318]; } storage; LocalTree* tree = (LocalTree*)&storage; tree->LocalTree::LocalTree();
 int status;
 if (!input->IsDwordSet_0x20()) {
  ExceptionIterator it; it.index = 0;
  struct { int data[8]; } namebuf; char* name = (char*)&namebuf; name[0] = 0; int value = 0; it.owner = input;
  while (it.FUN_004223B0(name,32,&value)) {
   unsigned key = (unsigned)handler->Get(name);
   int saved = value;
   tree->tree.FUN_0043BF50(&key)[0] = saved;
   name[0] = 0; value = 0;
  }
  FeslIterator iter(input);
  Achievement achievement;

  while (iter.FUN_004263A0(&achievement)) handler->Get((char*)achievement.name)->count = achievement.count;
  FUN_0041E7B0(0x41434849,0x45564e52,0);
  unsigned code = input->GetDword_0x20();
  FUN_00437650_context* service = DAT_00C1D9E4->Get();
  status = service->FUN_00437650(code);
 callbacks.FUN_004380E0((Callback)FUN_00437BA0,(int)handler,status,(int)tree);
 } else {
  unsigned code = input->GetDword_0x20();
  if (code == 0x4a4d) { FUN_00437650_context* service = DAT_00C1D9E4->Get(); status = service->FUN_00437650(-711); }
  else { code = input->GetDword_0x20(); FUN_00437650_context* service = DAT_00C1D9E4->Get(); status = service->FUN_00437650(code); }
 callbacks.FUN_004380E0((Callback)FUN_00437BA0,(int)handler,status,(int)tree);
 }
 handler->Destroy(0);
 Fesl::Allocator::GetInstance()->Free(handler,2);
 tree->LocalTree::~LocalTree();
}







