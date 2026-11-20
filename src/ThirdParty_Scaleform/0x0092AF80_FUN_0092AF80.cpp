struct Data98 { int pad0[20]; unsigned char flags; };
struct Data9C { int pad0[71]; int ptr11C; };
struct GFxEditTextCharacter { int pad0[38]; Data98* field98; Data9C* field9C; int FUN_0092AF80(); };
// Tests the two flags from the override or the fallback data.
// FUNCTION: 0x0092AF80
int GFxEditTextCharacter::FUN_0092AF80() {
 int p = field9C->ptr11C;
 unsigned char b;
 if (p) b = *(unsigned char*)(p + 0x64) & 1;
 else b = (field98->flags >> 3) & 1;
 if (b) {
   if (p) b = (*(unsigned char*)(p + 0x64) >> 1) & 1;
   else b = (field98->flags >> 5) & 1;
   if (!b) return 0;
 }
 return 1;
}
