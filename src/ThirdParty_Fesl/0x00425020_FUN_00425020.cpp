struct Entry00425020 { int key; int data[22]; };
struct Table00425020 { int pad[11]; Entry00425020* first; Entry00425020* last; Entry00425020* Find(int key); };
// Returns the matching entry, or null.
// FUNCTION: 0x00425020
Entry00425020* Table00425020::Find(int key) {
 unsigned count = last - first;
 unsigned i = 0;
 if (count != 0) {
  Entry00425020* p = (Entry00425020* volatile&)first;
  do { if (p->key == key) return p; ++i; ++p; } while (i < count);
 }
 return 0;
}
