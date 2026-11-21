namespace DirtySDK {
struct ProtoSSLRef;
struct ProtoAriesRef {
 ProtoSSLRef* ssl; char pad04[6]; unsigned short port; unsigned addr; char pad10[8]; int ladr; int lprt; char pad20[0x40]; int stat; char pad64[8]; int obuf1; int obuf2; char pad74[8]; int ibuf1; int ibuf2; int ibufActive; char pad88[0xc]; short secu; char pad96[0x56]; int cryp;
};
unsigned SocketNtohl(volatile unsigned);
unsigned short SocketNtohs(unsigned short);
int ProtoSSLStat(ProtoSSLRef*, int, void*, int);
// FUNCTION: 0x00446140
int ProtoAriesStatus(ProtoAriesRef* ref, int select, void* buffer, int length) {
 if (select == 'addr') return SocketNtohl(ref->addr);
 if (select == 'cryp') return ref->cryp;
 if (select == 'ibuf') { if (ref->ibufActive) return ref->ibuf1-ref->ibuf2; return 0; }
 if (select == 'ladr') return ref->ladr;
 if (select == 'lprt') return ref->lprt;
 if (select == 'obuf') return ref->obuf1-ref->obuf2;
 if (select == 'port') return SocketNtohs(ref->port);
 if (select == 'secu') return ref->secu;
 if (select == 'stat') return ref->stat;
 if (ref->ssl) return ProtoSSLStat(ref->ssl, select, buffer, length);
 return -1;
}
}
