struct Record { float a; int b, c, d, e, f, g; };
struct Pair { int a,b; };
struct Buffer { unsigned count; int unk4, unk8; Record** blocks; void FUN_009E5E90(const void*); };
struct Storage { int value; void Insert(Pair*); };
struct Item { char pad[16]; char* flags; Record* record; };
struct Arg { int unk0; Item* item; int unk8; };
struct SourceData { char pad[28]; int value; };
struct Source { SourceData* data; int a,b; };
struct Object { char pad[0x2c]; int index; char pad30[0x120]; Buffer buffer; char pad160[4]; Storage storage; void FUN_009E6F30(Arg*, Source*, float); };
// Adds a record for an enabled item and updates its reference count.
// FUNCTION: 0x009E6F30
void Object::FUN_009E6F30(Arg* arg, Source* source, float value) {
 if (arg && arg->item && arg->item->flags[index]) {
  Item* item = arg->item;
  if (!item->record) {
   Record r;
   r.b=source->data->value; r.a=value; r.c=arg->unk8; r.d=-1; r.e=storage.value; r.f=0; r.g=-1;
   Buffer* b = &buffer; b->FUN_009E5E90(&r);
   unsigned n=b->count-1;
   item->record=&b->blocks[n>>4][n&15];
  }
  Pair p; p.a=source->b; p.b=source->a;
  storage.Insert(&p);
  item->record->f++;
 }
}

