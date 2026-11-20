#include <string.h>
namespace DirtySDK {
struct ProtoAriesRef { char pad0[0x6c]; int length; char pad70[8]; char* buffer; char pad7c[0x1a]; short unk96; char pad98[0x54]; int secure; };
void ProtoAriesUpdate(ProtoAriesRef*);
int ProtoAriesCompactSendBuffer(int);
int ProtoAriesSecureGrow(int*, int);
int ProtoAriesSecureSign(int*, const void*, int);
void ProtoAriesSecureEncrypt(int*, void*, int);
// FUNCTION: 0x00446710
int ProtoAriesSend(ProtoAriesRef* ref, int type, int subtype, const char* data, int length) {
 ProtoAriesUpdate(ref);
 if (length < 0) length = strlen(data) + 1;
 int size = ProtoAriesSecureGrow(&ref->secure, length + 12);
 if (ProtoAriesCompactSendBuffer(size) < size) return -1;
 char* out = ref->buffer + ref->length;
 if (length > 0) memcpy(out + 12, data, length);
 ref->length += size;
 out[8] = (char)(size >> 24);
 out[9] = (char)(size >> 16);
 out[10] = (char)(size >> 8);
 out[11] = (char)size;
 out[0] = (char)(type >> 24);
 out[1] = (char)(type >> 16);
 out[2] = (char)(type >> 8);
 out[3] = (char)type;
 out[4] = (char)(subtype >> 24);
 out[5] = (char)(subtype >> 16);
 out[6] = (char)(subtype >> 8);
 out[7] = (char)subtype;
 ProtoAriesSecureSign(&ref->secure, out, size);
 ProtoAriesSecureEncrypt(&ref->secure, out, size);
 if (type == 0x40746963) ref->unk96 = 0;
 ProtoAriesUpdate(ref);
 return 0;
}
}

