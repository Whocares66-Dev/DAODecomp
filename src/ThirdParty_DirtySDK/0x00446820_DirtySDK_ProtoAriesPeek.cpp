namespace DirtySDK {
struct ProtoAriesRef { char pad[0x7c]; unsigned size; int received; unsigned char *buffer; };
void ProtoAriesUpdate(ProtoAriesRef*);
// FUNCTION: 0x00446820
int ProtoAriesPeek(ProtoAriesRef* ref, unsigned int* type, unsigned int* subtype, const char** payload) {
 int size = ref->size;
 if (!size || ref->received != size) {
  if (!type && !subtype && !payload) return -1;
  ProtoAriesUpdate(ref);
  size = ref->size;
  if (!size || ref->received != size) return -1;
 }
 unsigned char* data = ref->buffer;
 size = ref->size + -12;
 const char* body = (const char*)data + 12;
 if (size < 1) body = "";
 else ((char*)body)[size] = 0;
 if (type) *type = (data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];
 if (subtype) *subtype = (data[4]<<24)|(data[5]<<16)|(data[6]<<8)|data[7];
 if (payload) *payload = body;
 return size;
}
}
