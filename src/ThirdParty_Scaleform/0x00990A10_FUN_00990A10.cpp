class FUN_00990A10_Class {
public:
 char unk0;
 int FUN_00990A10(const unsigned short*, int, const unsigned short*, int);
};
// Compares two bounded UTF-16 sequences.
// FUNCTION: 0x00990A10
int FUN_00990A10_Class::FUN_00990A10(const unsigned short* a, int n, const unsigned short* b, volatile int m) {
 if (n) {
  a = (const unsigned short* volatile&)a;
  int count = m;
  int original = count; m = n;
  unsigned x, y;
  do {
   x = *a++; y = *b++;
   --n;
   if (!n || !x) break;
   if (x != y) return x - y;
   --count;
  } while (count);
  if (x == y && count && (!unk0 || n)) return m - original;
  return x - y;
 }
 return -(volatile int&)m;
}



