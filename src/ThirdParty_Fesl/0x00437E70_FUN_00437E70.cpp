namespace Fesl {
struct FeslDateTime {
 int data[28];
 FeslDateTime(const FeslDateTime&);
};
}
struct FeslPacketCopy { int data[28]; FeslPacketCopy* copy(const FeslPacketCopy&); };
struct Node { Node* next; Node* prev; Fesl::FeslDateTime value; };
// Sorts records in a linked range using the supplied comparison.
// FUNCTION: 0x00437E70
void FUN_00437E70(Node* first, Node* last, bool (__cdecl *compare)(Fesl::FeslDateTime, Fesl::FeslDateTime)) {
 if (first != last) {
  for (Node* i = first->next; i != last; i = i->next) {
   Fesl::FeslDateTime value(i->value);
   Node* previous = i->prev;
   Node* current = i;
   while (current != first) {
    if (!compare(value, previous->value)) break;
    ((FeslPacketCopy*)&current->value)->copy(*(FeslPacketCopy*)&previous->value);
    current = current->prev;
    previous = previous->prev;
   }
   ((FeslPacketCopy*)&current->value)->copy(*(FeslPacketCopy*)&value);
  }
 }
}
