struct Rec { Rec* operator=(const Rec&); };
struct Node { Node* next; Node* prev; Rec value; };
struct FeslIter { Node* p; FeslIter(Node* n) : p(n) {} FeslIter(const FeslIter& x) : p(x.p) {} };
namespace Fesl { class FeslDateTime { public: void FUN_00438560(Node*, Node*, Node*, int); }; }
struct FeslList {
 Node* head;
 FeslIter erase(FeslIter, FeslIter);
 void FUN_0043AB40(Node*, Node*, Node*, int);
 FeslList& FUN_0043C030(const FeslList* rhs);
};
// Copies records from another list, erasing or appending the remainder.
// FUNCTION: 0x0043C030
FeslList& FeslList::FUN_0043C030(const FeslList* rhs) {
 if (this != rhs) {
  Node* a = head;
  Node* b = rhs->head;
  while (a != (Node*)this && b != (Node*)rhs) {
   a->value = b->value;
   a = a->next;
   b = b->next;
  }
  if (b == (Node*)rhs) {
   FeslIter first(a); FeslIter last((Node*)this);
   erase(first, last);
  } else {
   FUN_0043AB40((Node*)this, b, (Node*)rhs, (int)*(const FeslList* volatile*)&rhs);
  }
 }
 return *this;
}



