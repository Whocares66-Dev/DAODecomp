struct Listener { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(int, float); };
struct Entry { unsigned flags; Listener* listener; };
struct Container { Entry* entries; int count; void FUN_009DAE60(int, float); };
// Walks entries backwards, notifying listeners or clearing a flag.
// FUNCTION: 0x009DAE60
void Container::FUN_009DAE60(int a, float b) {
 int n = count;
 for (int i = n - 1; i >= 0 && n == count; --i) {
  Entry* e = &entries[i];
  if ((e->flags & 3) == 0) e->listener->f68(a, b);
  else e->flags &= ~1;
 }
}
