struct Entry { int type; const wchar_t* text; unsigned length; };
struct Entries { Entry* data; unsigned count; };
struct Format { int pad[9]; int value; unsigned short unk28; unsigned short flags; __forceinline void Set(int v) { flags |= 0x100; value = v; } };
struct Item { int pad[11]; Format format; };
struct Items { Item** data; unsigned count; };
int __cdecl FUN_00985880(const wchar_t*, const char*, int);
// Applies a display value to each item.
// FUNCTION: 0x009AA310
void __stdcall FUN_009AA310(Items* items, Entries* entries) {
 unsigned index = 0;
 if (entries->data[0].type == 2) { index = 1; if (entries->count < 2) return; }
 Entry* e = &entries->data[index];
 int type = e->type;
 if (type != 0 && (type != 1 || e->length <= 2)) return;
 const wchar_t* text = e->text;
 unsigned length = e->length;
 if (type == 1) { text++; length -= 2; }
 int value = 0;
 if (FUN_00985880(text, "inline", length < 6 ? length : 6) == 0) value = 0;
 else if (FUN_00985880(text, "block", length < 5 ? length : 5) == 0) value = 1;
 else if (FUN_00985880(text, "none", length < 4 ? length : 4) == 0) value = 2;
 for (unsigned i = 0; i < items->count; ++i) { Item* item = items->data[i]; item->format.Set(value); }
}

