#include <string.h>
namespace DirtySDK {
struct Secure { char pad[0x14]; int received, length, offset; char pad20[0x4938]; char data[1]; };
struct ProtoSSL { void* socket; char pad[0x118]; int state, closed; Secure* secure; };
void ProtoSSLUpdate(ProtoSSL*);
int SocketRecvfrom(void*, char*, int, int, void*, void*);
// FUNCTION: 0x0044EC00
int ProtoSSLRecv(ProtoSSL* ref, char* buf, int len) {
 Secure* s = ref->secure;
 int result = -1;
 if (ref->state == 30) {
  result = 0;
  if (s->received == 0 || s->received != s->length) ProtoSSLUpdate(ref);
  if (s->length < 5 || s->received < s->length) {
   if (ref->closed) { result = -1; goto done; }
  }
  if (s->received == s->length && s->offset < s->length && s->data[0] == 0x17) {
   result = s->length - s->offset;
   if (result > len) result = len;
   memcpy(buf, s->data + s->offset, result);
   s->offset += result;
   if (s->offset >= s->length) { s->offset = 0; s->length = 0; s->received = 0; }
  }
 }
done:
 if (ref->state == 31) result = SocketRecvfrom(ref->socket, buf, len, 0, 0, 0);
 if (result > 0 && result < len) buf[result] = 0;
 return result;
}
}

