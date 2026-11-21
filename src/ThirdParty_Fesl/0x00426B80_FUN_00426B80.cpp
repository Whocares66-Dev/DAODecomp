struct ProtoAriesRef;
namespace DirtySDK { void ProtoAriesUpdate(ProtoAriesRef*); int ProtoAriesPeek(ProtoAriesRef*, unsigned*, unsigned*, const char**); int ProtoAriesRecv(ProtoAriesRef*, unsigned*, unsigned*, void*, int); }
extern int DAT_00AE19D0;
struct Message { unsigned type, subtype; const char* payload; int size; char unk10; int* vtable; int unk18; short unk1c; };
struct Callback { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(int); virtual void f4(Message*); };
struct FeslConnection { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); Callback* callback; ProtoAriesRef* aries; unsigned unk0c, unk10, unk14; bool unk18, unk19, unk1a; int FUN_00426B80(unsigned); };
// Updates the connection and dispatches received messages and timeout events.
// FUNCTION: 0x00426B80
int FeslConnection::FUN_00426B80(unsigned now) {
 if (!aries) return -202;
 DirtySDK::ProtoAriesUpdate(aries);
 const char* payload;
 Message msg;
 msg.type=0; msg.subtype=0; msg.payload=0; msg.size=0; msg.unk10=0; msg.vtable=&DAT_00AE19D0; msg.unk18=0; msg.unk1c=0;
 int n=DirtySDK::ProtoAriesPeek(aries,&msg.type,&msg.subtype,&payload);
 if (n>=0) {
  unk0c=0;
  if (msg.type == 0xffffffff) {
   if (msg.subtype == 0xffffffff) { if (!unk18) { unk18=true; callback->f1(); } }
   else if (msg.subtype == 0xfefefefe && unk18) { callback->f2(); unk18=false; }
  } else if (unk18) { msg.payload=payload; msg.size=n; callback->f4(&msg); }
  DirtySDK::ProtoAriesRecv(aries,&msg.type,&msg.subtype,0,0);
  unk14=now;
 }
 if (unk0c && now-unk0c>16000) { callback->f3(-201); f5(); }
 if (unk18 && unk19 && unk10>0 && now-unk14>unk10) { callback->f3(-206); f5(); }
 if (unk1a) { unk1a=false; callback->f3(-206); f5(); }
 return 0;
}
