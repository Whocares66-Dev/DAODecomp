namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*,unsigned);
struct FxName { struct Entry; mutable Entry** entry; static Entry** NullName; __forceinline bool operator==(const FxName& other) const { if(entry) return *entry==*other.entry; else { entry=NullName; Entry** p=other.entry; return *entry==*p; } } };
struct FxAnimGroup { int unk0; FxName name; int unk8[3]; ~FxAnimGroup(); };
struct FxAnimGroupNode { FxAnimGroup group; FxAnimGroupNode* next; FxAnimGroupNode* prev; static void __cdecl Construct(void*); };
struct FxList { FxAnimGroupNode* head; unsigned count; __forceinline FxAnimGroupNode* GetHead() { if(!head) { head=(FxAnimGroupNode*)FxAlloc(0x1c); FxAnimGroupNode::Construct(head); head->next=head; head->prev=head; } return head; } };
class FxActorInstance { public: char pad0[0x10]; FxName name; char pad14[0x20]; int unk34; void StopAnim(); };
struct FxInstanceNode { FxActorInstance* instance; FxInstanceNode* next; FxInstanceNode* prev; };
struct FxInstanceList { FxInstanceNode* head; __forceinline FxInstanceNode* GetHead() { if(!head) { FxInstanceNode* node=(FxInstanceNode*)FxAlloc(0xc); head=node; if(node) { node->next=0; node->prev=0; } head->next=head; head->prev=head; } return head; } };
class FxActor { public: char pad0[0x6078]; FxList list; FxInstanceList instances; bool UnmountAnimSet(const FxName&, bool, int*); };
} }
using namespace OC3Ent::Face;
// FUNCTION: 0x00A0B1D0
bool FxActor::UnmountAnimSet(const FxName& name, bool stop, int* result) {
 FxAnimGroupNode* it=list.GetHead()->next; FxAnimGroupNode* end=list.GetHead();
 for (;it!=end;it=it->next) if(it->group.name==name) goto found;
 if(it==end) { if(result) *result=1; return false; }
 found: FxInstanceNode* p=instances.GetHead()->next; FxInstanceNode* e=instances.GetHead();
 for(;p!=e;p=p->next) { FxActorInstance* instance=p->instance; if(instance->unk34!=2 && instance->name==name) { if(!stop) { if(result) *result=2; return false; } instance->StopAnim(); } }
 if(it!=list.head) { it->prev->next=it->next; it->next->prev=it->prev; it->group.~FxAnimGroup(); FxFree(it,0x1c); --list.count; }
 if(result) *result=3; return true;
}

