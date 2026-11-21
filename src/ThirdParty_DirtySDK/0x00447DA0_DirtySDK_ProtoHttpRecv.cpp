#include <string.h>
namespace DirtySDK {
struct ProtoHttpRef { char pad0[0x18]; int state; char pad1[0x10]; int unk2C; char pad2[4]; char *buffer; int size; int offset; int end; int unk44; int unk48; char pad3[0xd69-0x4c]; char chunked, pending; char pad4[4]; char compact; };
void ProtoHttpUpdate(ProtoHttpRef*);
int ProtoHttpNextChunk(int);
// FUNCTION: 0x00447DA0
int ProtoHttpRecv(ProtoHttpRef* ref, void* out, int min, int max) {
 if (ref->state == 7) return -2;
 if (ref->state != 5 && ref->state != 6) return -3;
 if (ref->pending == 1) return -4;
 if (max < 1) return 0;
 if (min < 1) min = 1;
 if (max < min) max = min;
 if (min > ref->size) min = ref->size;
 if (max > ref->size) max = ref->size;
 if (min > ref->size - ref->offset || ref->compact == 1) {
  memmove(ref->buffer, ref->buffer + ref->offset, ref->end - ref->offset);
  ref->end -= ref->offset;
  ref->offset = 0;
  ref->compact = 0;
  ProtoHttpUpdate(ref);
 }
 int count;
 if (ref->chunked == 1) count = ProtoHttpNextChunk(max);
 else { count = ref->end - ref->offset; if (count > max) count = max; }
 if (count == 0 && ref->state == 6) return -1;
 if (count < min && ref->unk44 != ref->unk2C) return 0;
 if (out) memcpy(out, ref->buffer + ref->offset, count);
 ref->offset += count;
 if (ref->chunked == 1 && ref->unk48 == 0) ref->offset += 2;
 return count;
}
}
