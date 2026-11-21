struct Param { int unk00; char pad04[0x58]; };
struct Owner {
 char pad0[0x2c]; Param* first; Param* last;
 void FUN_00429F00(Param*, int); void FUN_0042E340(int);
 __forceinline Param* Find(int value) {
  unsigned count = last - first;
  unsigned i = 0;
  if (count) {
   Param* start = *(Param* volatile*)&first;

   do {
    Param* p = start + i;
    if (p->unk00 == value) return p;
    ++i;
   } while (i < count);
  }
  return 0;
 }
};
// Finds a request by its identifier and reports a timeout.
// FUNCTION: 0x0042E340
void Owner::FUN_0042E340(int value) {
 FUN_00429F00(Find(value), -0x68);
}

