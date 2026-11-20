struct FeslPacketCopy { FeslPacketCopy* copy(const FeslPacketCopy&); };
struct Node { Node* next; Node* prev; FeslPacketCopy value; };
struct Iterator { Node* node; Iterator(Node* p) : node(p) {} Iterator(const Iterator& p) : node(p.node) {} };
namespace Fesl {
class FeslDate { public: void FeslDate_Constructor_or_Destructor(Node**, Iterator, Iterator); };
class FeslDateTime { public:
 Node* next;
 void FUN_00438740(Node*, Node*, Node*, int);
 FeslDateTime* FUN_00438DF0(FeslDateTime*);
};
}
// Assigns linked records from another list, updating or removing existing records.
// FUNCTION: 0x00438DF0
Fesl::FeslDateTime* Fesl::FeslDateTime::FUN_00438DF0(FeslDateTime* src) {
 FeslDateTime* other = *(FeslDateTime* volatile*)&src;
 if (this != other) {
  Node* i = next;
  Node* j = other->next;
  while (i != (Node*)this && j != (Node*)other) {
   i->value.copy(j->value);
   i = i->next;
   j = j->next;
  }
  if (j == (Node*)other) {
   Iterator a(i), b((Node*)this);
   ((FeslDate*)this)->FeslDate_Constructor_or_Destructor((Node**)&src, a, b);
  } else {
   FUN_00438740((Node*)this, j, (Node*)other, (int)*(FeslDateTime* volatile*)&src);
  }
 }
 return this;
}





