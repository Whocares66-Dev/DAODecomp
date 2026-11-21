class FUN_009A0280_Class { public: void FUN_009A0280(unsigned char); };
struct Entry { unsigned type; const wchar_t* text; unsigned length; };
struct Args { Entry* entries; unsigned count; };
struct Items { FUN_009A0280_Class** entries; unsigned count; };
int __cdecl FUN_00985880(const wchar_t*, const char*, int);
// Applies the none or underline value to each item.
// FUNCTION: 0x009AA820
void __stdcall FUN_009AA820(Items* items, Args* args) {
 unsigned i = 0;
 if (args->entries[0].type == 2) { i = 1; if (args->count < 2) return; }
 Entry* e = &args->entries[i];
 if (e->type != 0 && (e->type != 1 || e->length <= 2)) return;
 unsigned len = e->length;
 const wchar_t* text = e->text;
 if (e->type == 1) { text += 1; len -= 2; }
 if (FUN_00985880(text, "none", len < 4 ? len : 4) == 0) {
   for (unsigned j=0; j<items->count; ++j) items->entries[j]->FUN_009A0280(0);
 } else if (FUN_00985880(text, "underline", len < 9 ? len : 9) == 0) {
   for (unsigned j=0; j<items->count; ++j) items->entries[j]->FUN_009A0280(1);
 }
}
