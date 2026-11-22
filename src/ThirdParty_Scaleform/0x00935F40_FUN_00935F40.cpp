struct RefObj { char pad[12]; int unkC; void FUN_009802B0(); };
struct Data { RefObj** data; char pad[12]; void FUN_00934A90(unsigned); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); };
struct Log { virtual void unused(); virtual bool enabled(); };
void FUN_0092FDD0(char*, const char*, ...);
__forceinline bool BufferEmpty(unsigned size, char* text) { if (size < 1 || *text == 0) return true; return false; }
struct Buffer { char pad[16]; char* text; unsigned size; __forceinline bool IsEmpty() const { if (size < 1 || *text == 0) return true; return false; } };
struct Context { int pad[4]; __forceinline char* GetData() {return (char*)this+0x10;} };
struct FUN_00935F40Receiver {
 char pad[16]; Buffer* buffer; Data data; unsigned offset;
 void FUN_00935F40(Context** context, unsigned start, unsigned length, Log* log);
};
// Processes the dictionary in the action buffer.
// FUNCTION: 0x00935F40
void FUN_00935F40Receiver::FUN_00935F40(Context** context, unsigned start, unsigned length, Log* log) {
 char* text = BufferEmpty(buffer->size, buffer->text) ? 0 : buffer->text;
 if (offset == start) return;
 if (offset != (unsigned)-1) {
  if (log->enabled()) FUN_0092FDD0((char*)log, "Error: ProcessDeclDict(%d, %d) - DeclDict was already processed at %d\n", start, length, offset);
  return;
 }
 offset = start;
 unsigned count = ((unsigned char)text[start+4] << 8) | (unsigned char)text[start+3];
 unsigned pos = start + 2;
 data.FUN_00934A90(count);
 for (unsigned i=0; i<count; ++i) {
  RefObj* obj = ((FUN_009804B0Receiver*)((*context)->GetData()+0x22c))->FUN_009804B0(text+pos+3);
  ++obj->unkC;
  RefObj** slot = &data.data[i]; ++obj->unkC;
  { RefObj* old = *slot; if (--old->unkC == 0) old->FUN_009802B0(); }
  *slot = obj;
  if (--obj->unkC == 0) obj->FUN_009802B0();
  while (text[pos+3]) {
   if (pos >= length) {
    if (log->enabled()) FUN_0092FDD0((char*)log, "Error: Action buffer dict length exceeded\n");
    for (; i<count; ++i) {
     obj = ((FUN_009804B0Receiver*)((*context)->GetData()+0x22c))->FUN_009804B0("<invalid>");
     ++obj->unkC;
     slot = &data.data[i]; ++obj->unkC;
     { RefObj* old = *slot; if (--old->unkC == 0) old->FUN_009802B0(); }
     *slot = obj;
     if (--obj->unkC == 0) obj->FUN_009802B0();
    }
    return;
   }
   ++pos;
  }
  ++pos;
 }
}
