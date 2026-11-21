namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
void FUN_00915D20();
void FUN_009105E0(char*, const char*, char*);
struct FUN_00917380_owner { void FUN_00917380(const void*, unsigned); };
struct StandIn {
 char pad[0x15]; char flag; char pad16[0x12]; int pos; int end; int other; char* data;
 int Lookup() const; void FUN_00915D20();
};
struct Input { char pad[0x1c]; char log[12]; FUN_00917380_owner* owner; int unk2C; StandIn local; char pad64[0x310-0x30-sizeof(StandIn)]; StandIn* stream; };
// Reads metadata from the stream, stores it, and logs its contents.
// FUNCTION: 0x00911000
void __stdcall FUN_00911000(Input* p, int) {
 StandIn* s = p->stream ? p->stream : &p->local;
 int n = s->Lookup();
 s = p->stream ? p->stream : &p->local;
 int size = s->end - s->other - s->pos + n;
 char* buf = (char*)GMemory::Alloc(size + 1);
 if (buf) {
  for (int i=0; i<size; ++i) {
   if (!p->stream) s = &p->local; else s = p->stream;
   s->flag = 0;
   if (s->end - s->pos < 1) s->FUN_00915D20();
   int pos = s->pos;
   char c = *(pos + s->data);
   s->pos = pos + 1;
   buf[i] = c;
  }
  p->owner->FUN_00917380(buf,size);
  int length = size;
  if (length >= 255) length = 255;
  buf[length] = 0;
  FUN_009105E0(p->log,"  metadata: %s\n",buf);
  GMemory::Free(buf);
 }
}




