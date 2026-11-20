namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
class FxActor;
} }
class Stub { public: unsigned GetDword_0x10(); };
namespace OC3Ent { namespace Face {
class FxActor { public:
 virtual Stub* vfunction0();
 virtual void vfunction1();
 virtual void vfunction2(int);
 static bool RemoveActor(FxActor* actor);
};
} }
struct FxListNode { OC3Ent::Face::FxActor* value; FxListNode* next; FxListNode* prev; };
struct FxList { FxListNode* head; FxListNode** FUN_00A0A2A0(FxListNode**, OC3Ent::Face::FxActor**); };
struct FaceNode;
struct FaceList { void Remove(FaceNode*); };
extern FxList* DAT_00C4BD40;
extern unsigned char DAT_00C1B9C8;
// FUNCTION: 0x00A0AAF0
bool OC3Ent::Face::FxActor::RemoveActor(FxActor* actor) {
 if (DAT_00C4BD40 && actor) {
  FxListNode* it;
  DAT_00C4BD40->FUN_00A0A2A0(&it, &actor);

  FxList* list = DAT_00C4BD40;
  if (!list->head) {
   FxListNode* n = (FxListNode*)FxAlloc(12);
   list->head = n;
   if (n) { n->next = 0; n->prev = 0; }
   list->head->next = list->head;
   list->head->prev = list->head;
  }
  FxListNode* node = (FxListNode* volatile&)it;
  if (node != list->head) {
   if (DAT_00C1B9C8) {
    FxActor* p = node->value;
    Stub* type = p->vfunction0();
    unsigned size = type->GetDword_0x10();
    p->vfunction2(0);
    FxFree(p, size);
   }
   ((FaceList*)DAT_00C4BD40)->Remove((FaceNode*)node);
   return true;
  }
 }
 return false;
}



