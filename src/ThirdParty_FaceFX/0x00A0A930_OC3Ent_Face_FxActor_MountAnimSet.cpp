namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
struct FxName {
 struct Entry;
 mutable Entry** entry;
 static Entry** NullName;
 __forceinline Entry** GetEntry() const { if (entry) return entry; entry=NullName; return entry; }
 __forceinline bool operator==(const FxName& other) const { if (entry) return *entry == *other.entry; else { entry=NullName; Entry** p=other.entry; return *entry == *p; } }
};
struct FxAnimGroup { int unk0; FxName name; int unk8[3]; };
struct FxAnimGroupNode { FxAnimGroup group; FxAnimGroupNode* next; FxAnimGroupNode* prev; static void __cdecl Construct(void*); };
struct FxAnimSet { FxAnimGroup* GetAddress_0xC(); };
struct FxListIterator { FxAnimGroupNode* node; __forceinline FxListIterator(FxAnimGroupNode* p):node(p){} };
struct FxList {
 FxAnimGroupNode* head;
 FxAnimGroupNode** FUN_00A0A4F0(FxAnimGroupNode**, const FxAnimGroup&, FxListIterator);
 __forceinline FxAnimGroupNode* GetHead() { if (!head) { head=(FxAnimGroupNode*)FxAlloc(0x1c); FxAnimGroupNode::Construct(head); head->next=head; head->prev=head; } return head; }
};
class FxActor { public:
 char pad0[0x6058]; FxAnimGroup group; FxAnimGroup* groups; unsigned unk6070; unsigned count; FxList list;
 __forceinline unsigned Find(const FxName& name, unsigned n) {
 FxAnimGroupNode* it=list.GetHead()->next; FxAnimGroupNode* end=list.GetHead(); unsigned i=0;
 for (;it!=end;it=it->next,++i) if (it->group.name == name) return n+i+1;
 for (i=0;i<n;++i) if (groups[i].name == name) return i+1;
 if (group.name == name) return 0; return (unsigned)-1;
 }
 bool MountAnimSet(FxAnimSet*, int*);
};
} }
using namespace OC3Ent::Face;
FxAnimGroupNode** __fastcall FxFace_InsertAnimationGroup(int*, void*, FxAnimGroupNode**, const FxAnimGroup&, FxListIterator);
// FUNCTION: 0x00A0A930
bool FxActor::MountAnimSet(FxAnimSet* set, int* result) {
 FxAnimGroup* anim = set->GetAddress_0xC();
 unsigned n=count;
 unsigned index=Find(anim->name,n);
 if (index == (unsigned)-1) {
  FxAnimGroupNode* out;
  list.FUN_00A0A4F0(&out, *anim, FxListIterator(list.GetHead()));
  if (result) *result=3;
  return true;
 }
 if (result) *result=0;
 return false;
}
