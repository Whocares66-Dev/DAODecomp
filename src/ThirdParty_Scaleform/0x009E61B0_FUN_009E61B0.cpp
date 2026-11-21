struct Point { float x,y; };
struct Record { unsigned a,b,c,d; };
struct ChunkedByteBuffer { unsigned count, capacity, unk8; unsigned **chunks; void FUN_009D79A0(unsigned); };
typedef struct { unsigned count,capacity,unk8; Point **chunks; void FUN_009E4BD0(unsigned); } Points;
struct Records { unsigned count,capacity,unk8; Record **chunks; };
struct InputData { char pad[20]; Point **chunks; };
struct Input { InputData *data; unsigned count, start, a,b; };
typedef struct { char pad0[0x30]; Points points; char pad40[4]; Records records; char pad54[0x38]; ChunkedByteBuffer indices; char pad9c[0x5c]; float minx,miny,maxx,maxy; } Context;
void __fastcall FUN_009E4C40(Records*, void*, unsigned);
__forceinline void AppendRecord(Records* records, void* self, const Record& r) {
 unsigned page=records->count >> 6;
 if (page >= records->capacity) FUN_009E4C40(records,self,page);
 records->chunks[page][records->count & 63]=r;
 ++records->count;
}
// Copies points into chunked storage and updates the bounds.
// FUNCTION: 0x009E61B0
void __fastcall FUN_009E61B0(Context* self, void*, Input *in, unsigned offset) {
 if (in->count < 2) return;
 Points *pts = &self->points;
 unsigned start = pts->count;
 Record r; r.a=start;
 for (unsigned i=0; i<((Input*)in)->count; ++i) {
  ChunkedByteBuffer *idx = &self->indices;
  unsigned index = in->start+i;
  Point p = in->data->chunks[index >> 8][index & 255];
  unsigned old = pts->count;
  unsigned page = idx->count >> 10;
  if (page >= idx->capacity) idx->FUN_009D79A0(page);
  idx->chunks[page][idx->count & 1023] = old;
  ++idx->count;
  page = pts->count >> 10;
  if (page >= pts->capacity) pts->FUN_009E4BD0(page);
  pts->chunks[page][pts->count & 1023] = p;
  ++pts->count;
  if (p.x < self->minx) self->minx=p.x;
  if (p.y < self->miny) self->miny=p.y;
  if (self->maxx < p.x) self->maxx=p.x;
  if (self->maxy < p.y) self->maxy=p.y;
 }
 r.b=pts->count-1; r.c=in->a+offset; r.d=in->b+offset;
 AppendRecord(&self->records, self, r);
}

