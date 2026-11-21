namespace Fesl {
struct Block { int x[8]; };
class FeslDate { public: virtual void f(); unsigned char a,b; unsigned short c; FeslDate(const FeslDate& o):a(o.a),b(o.b),c(o.c) {} };
class FeslDateTime : public FeslDate { public: unsigned char d,e,f; int g; Block h,i; __forceinline FeslDateTime(const FeslDateTime& o):FeslDate(o),d(o.d),e(o.e),f(o.f),g(o.g),h(o.h),i(o.i) {} };
}
struct FeslRecord {
 int a,b,c,d; Fesl::FeslDateTime date;
 FeslRecord(const FeslRecord&);
 FeslRecord& operator=(const FeslRecord&);
};
struct Node { Node* next; Node* prev; FeslRecord value; };
struct InlineRecord { int a,b,c,d; Fesl::FeslDateTime date; };
typedef bool (__cdecl *Compare)(InlineRecord, FeslRecord);
// Sorts records in a linked range using the supplied comparison.
// FUNCTION: 0x00437F20
void FUN_00437F20(Node* first, Node* last, Compare compare) {
 if (first != last) {
  for (Node* i = first->next; i != last; i = i->next) {
   FeslRecord temp(i->value);
   Node* p = i;
   Node* prev = i->prev;
   while (p != first && compare(*(InlineRecord*)&temp, prev->value)) {
    p->value = prev->value;
    p = p->prev;
    prev = prev->prev;
   }
   p->value = temp;
  }
 }
}

