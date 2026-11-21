#include <stddef.h>
namespace DirtySDK {
struct ProtoSSLRef;
struct ProtoHttpRef {
 ProtoSSLRef* ssl; char pad04[0x14]; int state; int code; int date; int unk24; int head; int body; char pad30[0x10]; int data; char pad44[0x24]; char htxt[0x400]; char rtxt[0x800]; char host[0x100]; unsigned char time; char padD69[7]; char info;
};
char* ds_strnzcpy(char*, const char*, size_t);
int ProtoSSLStat(ProtoSSLRef*, int, void*, int);
// FUNCTION: 0x00447590
int ProtoHttpStatus(ProtoHttpRef* ref, int select, char* buffer, int length) {
 if (select == 'sque') { if (ref->ssl) return ProtoSSLStat(ref->ssl, 'sque', 0, 0); return -1; }
 if (select == 'host') { ds_strnzcpy(buffer, ref->host, length); return 0; }
 if (select == 'rtxt') { ds_strnzcpy(buffer, ref->rtxt, length); return 0; }
 if (select == 'done') { if (ref->state == 7) return -1; return ref->state == 6; }
 if (select == 'data') { if (ref->state == 7) return -1; if (ref->state != 5 && ref->state != 6) return 0; return ref->data; }
 if (select == 'code') return ref->code;
 if (select == 'time') return ref->time;
 if (select == 'info') { if (ref->info) { if (buffer) ds_strnzcpy(buffer, ref->htxt, length); ref->info = 0; return ref->code; } return 0; }
 if (ref->state == 7) return -1;
 if (ref->state != 5 && ref->state != 6) return -2;
 if (select == 'head') return ref->head;
 if (select == 'body') return ref->body;
 if (select == 'date') return ref->date;
 if (select == 'htxt') { ds_strnzcpy(buffer, ref->htxt, length); return 0; }
 return -1;
}
}

