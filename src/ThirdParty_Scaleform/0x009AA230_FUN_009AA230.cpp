struct FUN_009A0280_Class { void FUN_009A0280(unsigned char); };
struct List { FUN_009A0280_Class** data; unsigned size; };
struct Entry { int type; const char* text; unsigned length; };
struct Entries { Entry* data; unsigned size; };
int FUN_00985740(const char*, const char*, int);
// Applies none or underline styling to each object according to the supplied entry.
// FUNCTION: 0x009AA230
void __stdcall FUN_009AA230(List* list, Entries* entries) {
 unsigned i = 0;
 if (entries->data[0].type == 2) { i = 1; if (entries->size < 2) return; }
 Entry* e = &entries->data[i];
 if (e->type != 0 && (e->type != 1 || e->length <= 2)) return;
 unsigned length = e->length;
 const char* text = e->text;
 if (e->type == 1) { ++text; length -= 2; }
 unsigned n = length < 4 ? length : 4;
 if (FUN_00985740(text, "none", n) == 0) {
  for (unsigned j = 0; j < list->size; ++j) list->data[j]->FUN_009A0280(0);
 } else {
  if (length >= 9) length = 9;
  if (FUN_00985740(text, "underline", length) == 0)
   for (unsigned j = 0; j < list->size; ++j) list->data[j]->FUN_009A0280(1);
 }
}
