struct Cursor { int unk0; unsigned index, previous, older; const char* text; };
struct Link { void* unk0; Cursor* entry; unsigned value; };
struct Change { int unk0; const char* text; unsigned before, after, index, count, parent; };
struct Context {
 char pad0[0x2c]; int offset; char pad30[0x11c]; Link* links;
 void FUN_009E6D30(Cursor*, unsigned);
 void FUN_009E6EA0(Link*, const char*);
 void FUN_009E7660(Link*, Change*, unsigned);
};
// Applies a sequence of link and cursor updates.
// FUNCTION: 0x009E7660
void Context::FUN_009E7660(Link* link, Change* volatile change, unsigned value) {
 struct State {
  Link* parent; Cursor* cursor; unsigned unk8; unsigned index, count, last;
  unsigned unk18, unk1C; unsigned after; const char* text; bool first;
 } state;
 Change* saved = change;
 state.parent = saved->parent == -1 ? link : &links[saved->parent];
 state.count = saved->count;
 state.index = saved->index;
 state.last = saved->after;
 unsigned before = saved->before;
 state.after = links[state.index].value;
 state.text = change->text;
 state.first = true;
 const char* oldText = link->entry->text;
 for (;;) {
  if (state.first) {
   state.cursor = link->entry;
   if (before != -1) FUN_009E6D30(state.cursor, before | 0x40000000);
   if (state.after != -1) FUN_009E6D30(state.cursor, state.after & 0xbfffffff);
  } else if (before != state.after) {
   FUN_009E6EA0(link, oldText);
   Cursor* cursor = link->entry;
   if (value != -1) {
    FUN_009E6D30(cursor, value | 0x40000000);
    FUN_009E6D30(cursor, value & 0xbfffffff);
   }
   cursor = link->entry;
   if (before != -1) FUN_009E6D30(cursor, before | 0x40000000);
   if (state.after != -1) FUN_009E6D30(cursor, state.after & 0xbfffffff);
  }
  if (state.text != oldText || !link->entry) {
   if (!state.text[offset]) link->entry = 0;
   else {
    if (state.first) link = state.parent;
    FUN_009E6EA0(link, state.text);
    Cursor* cursor = link->entry;
    if (before != -1) FUN_009E6D30(cursor, before | 0x40000000);
    if (state.after != -1) FUN_009E6D30(cursor, state.after & 0xbfffffff);
   }
  }
  state.first = false;
  unsigned remaining = state.count;
  if (!remaining) break;
  Link* array = links;
  before = state.after;
  unsigned oldIndex = state.index;
  state.count = remaining - 1;
  state.index = oldIndex + 1;
  link = &array[oldIndex];
  state.after = state.count ? array[state.index].value : state.last;
  state.text = *(const char**)((char*)link->unk0 + 0x28);
 }
 change->count = 0;
}

