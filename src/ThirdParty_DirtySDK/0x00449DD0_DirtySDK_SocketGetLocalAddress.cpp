typedef unsigned int SOCKET; typedef unsigned long DWORD;
struct sockaddr { unsigned short sa_family; short port; int addr; int zero1; int zero2; };
struct hostent { char *h_name; char **h_aliases; short h_addrtype; short h_length; char **h_addr_list; };
extern "C" { SOCKET __stdcall socket(int,int,int); int __stdcall closesocket(SOCKET); int __stdcall connect(SOCKET,const sockaddr*,int); int __stdcall getsockname(SOCKET,sockaddr*,int*); int __stdcall gethostname(char*,int); hostent* __stdcall gethostbyname(const char*); int __stdcall WSAGetLastError(); int __stdcall WSAIoctl(SOCKET,DWORD,void*,DWORD,void*,DWORD,DWORD*,void*,void*); }
#define AF_INET 2
#define SOCK_DGRAM 2
#define INVALID_SOCKET (~0U)
#include <string.h>
namespace DirtySDK {
struct SocketState { char pad[0x1050]; int version; unsigned int address; };
extern SocketState *g_socketState;
static __forceinline unsigned int GetAddr(sockaddr *a) {
 unsigned char *p=(unsigned char*)a+4;
 return (p[0]<<24)|(p[1]<<16)|(p[2]<<8)|p[3];
}
static __forceinline void SetAddr(sockaddr *a, unsigned int v) {
 unsigned char *p=(unsigned char*)a+4;
 p[3]=(unsigned char)v; v>>=8; p[2]=(unsigned char)v; v>>=8; p[1]=(unsigned char)v; v>>=8; p[0]=(unsigned char)v;
}
// FUNCTION: 0x00449DD0
int SocketGetLocalAddress(sockaddr *out, int outlen, sockaddr *dest, int destlen) {
 int len = destlen;
 SocketState *state=g_socketState;
 SocketState * volatile saved=state;
 if (outlen != destlen) return -1;
 if (dest->sa_family == AF_INET) {
 memcpy(out,dest,outlen);
 unsigned int addr=state->address;
 if (addr) { SetAddr(out,addr); return 0; }
 SetAddr(out,0);
 SOCKET s=socket(AF_INET,SOCK_DGRAM,0);
 if (s == INVALID_SOCKET) return 0;
 sockaddr local;
 if (saved->version >= 0x200) {
  memset(&local,0,sizeof(local));
  if (WSAIoctl(s,0xc8000014,dest,len,&local,16,(DWORD*)&outlen,0,0)<0) WSAGetLastError();
  else *(int*)((char*)out+4)=*(int*)((char*)&local+4);
  if (GetAddr(out)==0x7f000001) *(int*)((char*)out+4)=*(int*)((char*)dest+4);
 }
 if (!GetAddr(out)) {
  if (connect(s,dest,len)==0 && getsockname(s,&local,&outlen)==0)
   *(int*)((char*)out+4)=*(int*)((char*)&local+4);
 }
 if (!GetAddr(out)) {
  struct { int x0; int x1; int x2; int x3; int x4; int x5; int x6; int x7; int x8; int x9; int x10; int x11; int x12; int x13; int x14; int x15; int x16; int x17; int x18; int x19; int x20; int x21; int x22; int x23; int x24; int x25; int x26; int x27; int x28; int x29; int x30; int x31; int x32; int x33; int x34; int x35; int x36; int x37; int x38; int x39; int x40; int x41; int x42; int x43; int x44; int x45; int x46; int x47; int x48; int x49; int x50; int x51; int x52; int x53; int x54; int x55; int x56; int x57; int x58; int x59; int x60; int x61; int x62; int x63; } hostname;
  gethostname((char*)&hostname,256);
  hostent *host=gethostbyname((char*)&hostname);
  if (host) *(int*)((char*)out+4)=*(int*)*host->h_addr_list;
 }
 closesocket(s);
 return 0;
 }
 memset(out,0,outlen); return -3;
}
}







