struct Obj { void FUN_009A0E80(unsigned char); };
struct List { Obj** data; unsigned size; };
struct Entry { int type; const char* text; unsigned length; };
struct Entries { Entry* data; unsigned size; };
int FUN_00985740(const char*, const char*, int);
// Applies normal or italic styling to each object according to the supplied entry.
// FUNCTION: 0x009A9E10
void __stdcall FUN_009A9E10(List* list, Entries* entries) {
 unsigned i = 0;
 if (entries->data[0].type == 2) { i = 1; if (entries->size < 2) return; }
 Entry* e = &entries->data[i];
 if (e->type != 0 && (e->type != 1 || e->length <= 2)) return;
 unsigned length = e->length;
 const char* text = e->text;
 if (e->type == 1) { ++text; length -= 2; }
 unsigned n = length < 6 ? length : 6;
 if (FUN_00985740(text, "normal", n) == 0) {
  for (unsigned j = 0; j < list->size; ++j) list->data[j]->FUN_009A0E80(0);
 } else {
  if (length >= 6) length = 6;
  if (FUN_00985740(text, "italic", length) == 0)
   for (unsigned j = 0; j < list->size; ++j) list->data[j]->FUN_009A0E80(1);
 }
}
