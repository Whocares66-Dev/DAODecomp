#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void FUN_004226B0();
typedef void (__thiscall *ReleaseResource)(void*, int);

extern "C" int __cdecl printf(const char *format, ...);

struct FeslAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void *Alloc(unsigned int size, int flags);
    virtual void Free(void *p, int flags);
};
struct FeslLog {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void __cdecl Print(void *p, const char *msg);
};

extern FeslAllocator *DAT_00C1D9E0;
extern FeslLog *DAT_00C1D9E8;

namespace DirtySDK {
void Base64Encode(unsigned int len, const char *in, char *out);
}

struct FeslObj {
    void FUN_004248C0(int a, char *buf, unsigned int size);
    void FUN_004249C0(int a, const char *in, unsigned int len);
};

// Base64-encodes a buffer into a temporary allocation and passes it on.

struct FeslPart { void* unk0; void* unk4; int unk8; char unkC; };
struct FeslObject {
    int unk0, unk4; short unk8, unkA;
    int unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    char unk2C; char pad2D[3]; FeslPart part;
    FeslObject& FUN_0041F8D0(const FeslObject&);

};
struct FeslList { int count, first, last; };
struct FeslOwner { char pad0[0x33c4]; FeslList list; int FUN_00424F10(const FeslObject&); };
struct FeslData;
void __fastcall FUN_0041F960(FeslData*);
void* __fastcall FUN_00420DC0(int*, char, unsigned);
extern "C" unsigned __cdecl strlen(const char*);
extern "C" char* __cdecl strncpy(char*, const char*, unsigned);

// Allocates a list object and copies a null-terminated string into it.

struct Node { Node *left, *right, *parent; unsigned char color; };
Node* FUN_00421160(Node*, Node*);
Node* FUN_004211B0(Node*, Node*);
// Removes a node from a red-black tree and rebalances it.

class TagFieldOwner {
public:
    int FUN_0041FC40(const char* key);
};

namespace DirtySDK {
    void __cdecl TagFieldGetString(int field, char* buffer, int size, const char* fallback);
}

struct FeslEntry {
    int unk0;
    const char* unk4;
};

extern FeslEntry* PTR_PTR_00bf1094[];

__forceinline bool ReadTxn(TagFieldOwner* owner, int* buffer) {
    int field = owner->FUN_0041FC40("TXN");
    if (field) {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<char*>(buffer), 32, "");
        return true;
    }
    return false;
}

// Finds the entry whose name matches the TXN field.

struct ClockVtable {
    void* unk0;
    void* unk4;
    unsigned (__thiscall *unk8)(void*);
};

extern struct {
    ClockVtable* unk0;
} DAT_00BF1DD4;

namespace DirtySDK {
    struct ProtoAriesRef;
    struct ProtoAries;

    int ProtoAriesConnect(ProtoAriesRef*, const char* host, unsigned ip, int port);
    void ProtoAriesSecure(ProtoAries*, int enabled);
}

static __forceinline int Connect(unsigned short port, unsigned ip, DirtySDK::ProtoAriesRef* session) {
    return DirtySDK::ProtoAriesConnect(session, "fesl.ea.com", ip, port);
}

struct FeslAddress {
    int unk0;
    unsigned ip;
    unsigned short port;
};

struct FeslContext {
    int unk0;
    int unk4;
    DirtySDK::ProtoAriesRef* proto;
    unsigned connectTime;

    int FUN_00426B10(FeslAddress* address, bool secure);
};

// Starts the Aries connection and enables security if requested.

struct Receiver {
    int pad0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};

extern const char* DAT_00BF185C;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE2EF0[];
extern const char DAT_00AE3AEC[];
extern const char DAT_00AE3AE4[];
extern const char DAT_00ADFF52[];

// Forwards a transaction and its reason/message fields to the receiver.

struct Obj { int pad[6]; int unk18; void FUN_0041fe20(); void FUN_00424690(const char*, void*); };
extern void* DAT_00bf1880;

struct FeslTxn { int pad[6]; int unk18; void FUN_0041fe20(); void FUN_00424690(const char*, int); };
extern int DAT_00BF1850;

struct FUN_00427090 {
    void Call(void* value);
};

// Forwards one callback argument to FUN_00427090 on the other.

class FeslLogger {
public:
 virtual void f0();
 virtual char enabled(int,int,int);
 virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
 virtual void log(int,const char*,const char*,const char*,const char*);
};
extern FeslLogger* PTR_DAT_00bf1dec;
class FeslAssert {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void output(const char*);
 int unk4;
 void (__cdecl *unk8)(const char*,const char*,int);
 int FUN_00427630(const char*,const char*,int);
};
class FeslStatic { public: virtual ~FeslStatic(); };
__forceinline FeslLogger* logger() { static FeslStatic s; return PTR_DAT_00bf1dec; }
// Formats and reports an assertion, then invokes the optional callback.

struct ServiceHubImpl;
struct HostentT;
struct Entry;
typedef void (__cdecl *Callback)(Entry*, int, int);

struct CallbackPayload {
    void* context;
    unsigned char bytes[16];

    __forceinline CallbackPayload() throw() {
        memset(bytes, 0, sizeof(bytes));
    }
};
struct Callbacks {
    Callback callback;
    CallbackPayload payload;
    __forceinline void clear() {
        callback = 0;
        payload.context = 0;
        memset(payload.bytes, 0, sizeof(payload.bytes));
    }
};
struct Entry {
    Callbacks callbacks;
    int port;
    HostentT* lookup;

    __forceinline Entry() throw() {
        callbacks.clear();
        port = 0;
        lookup = 0;
    }
};

struct Path {
    char components[3][33];
    void FUN_00422E30(const char* path) throw();
};

// The two interfaces also appear in the destructor at 0x00428380.
struct __declspec(novtable) FeslBaseA {
    virtual ~FeslBaseA() throw();
};
struct FeslBaseB {
    virtual ~FeslBaseB() throw();
    virtual void idle(unsigned) = 0;
};

struct FUN_00427EC0 : FeslBaseA, FeslBaseB {
    virtual ~FUN_00427EC0() throw();
    virtual void idle(unsigned);

    Entry entries[4];
    int count;
    ServiceHubImpl* hub;
    char host90[64];
    char hostD0[64];
    int port110, port114;
    Path path;

    FUN_00427EC0(ServiceHubImpl*);
};

// Initializes the hub's four hostname lookup slots, default hosts, ports and path.

// From src/ThirdParty_Fesl/0x004249C0_FUN_004249C0.cpp
// FUNCTION: 0x004249C0
void FeslObj::FUN_004249C0(int a, const char *in, unsigned int len)
{
    unsigned int size;
    char *buf;
    unsigned int enc = ((len + 2) / 3) * 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    size = enc + 1;
    buf = (char *)DAT_00C1D9E0->Alloc(size, 2);
    if (!buf) {
        DAT_00C1D9E8->Print(buf, "--- out of memory\n");
        return;
    }
    DirtySDK::Base64Encode(len, in, buf);
    FUN_004248C0(a, buf, size);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->Free(buf, 2);
}

// From src/ThirdParty_Fesl/0x00424F10_FUN_00424F10.cpp
// FUNCTION: 0x00424F10
int FeslOwner::FUN_00424F10(const FeslObject& other) {
    const char* src = *(const char**)((const char*)&other + 0xc);
    unsigned length = strlen(src) + 1;
    FeslObject* result = (FeslObject*)FUN_00420DC0((int*)&list, 0, length + 0x40);
    result->FUN_0041F8D0(other);
    char* dest = (char*)result + 0x40;
    FUN_0041F960((FeslData*)result);
    *(char**)((char*)result + 0xc) = dest;
    *(int*)((char*)result + 0x38) = 1;
    strncpy(dest, *(const char**)((const char*)&other + 0xc), length);
    return 0;
}

// From src/ThirdParty_Fesl/0x00425630_FUN_00425630.cpp
// FUNCTION: 0x00425630
void FUN_00425630(Node* node, Node* tree) {
 Node*& rootRef=tree->parent;
 Node*& leftmostRef=tree->right;
 Node*& rightmostRef=tree->left;
 Node *y = node, *x = 0, *p = 0;
 if (y->right == 0) x = y->left;
 else if (y->left == 0) x = y->right;
 else { y = y->left; while(y->right) y=y->right; x=y->left; }
 if (y == node) {
  p = y->parent;
  if (x) x->parent = p;
  if (node == rootRef) rootRef = x;
  else if (node == node->parent->right) node->parent->right = x;
  else node->parent->left = x;
  if (node == leftmostRef) {
   if (node->left) { Node* z=x; while(z->right) z=z->right; leftmostRef=z; }
   else leftmostRef = node->parent;
  }
  if (node == rightmostRef) {
   if (node->right) { Node* z=x; while(z->left) z=z->left; rightmostRef=z; }
   else rightmostRef = node->parent;
  }
 } else {
  ((Node* volatile&)node->right)->parent = y; y->right = node->right;
  if (y == node->left) p = y;
  else { p = y->parent; if (x) x->parent = p; p->right = x; y->left = node->left; node->left->parent = y; }
  if (node == rootRef) rootRef = y;
  else if (node == node->parent->right) node->parent->right = y;
  else node->parent->left = y;
  y->parent = node->parent;
  unsigned char c = y->color; y->color = node->color; node->color = c;
 }
 if(node->color == 1) {
 {
  if (x != rootRef) do {
   if (x && x->color != 1) break;
   if (x == p->right) {
    Node* w=p->left;
    if (w->color == 0) {
     w->color=1; w=p->left; p->color=0;
     Node* root=rootRef;
     p->left=w->right; if(w->right) w->right->parent=p;
     w->parent=p->parent;
     if(p==root) root=w; else if(p==p->parent->right) p->parent->right=w; else p->parent->left=w;
     w->right=p; p->parent=w; rootRef=root; w=p->left;
    }
    if ((!w->right || w->right->color==1) && (!w->left || w->left->color==1)) { w->color=0; x=p; p=p->parent; }
    else {
     if (!w->left || w->left->color==1) { w->right->color=1; w->color=0; rootRef=FUN_004211B0(w,rootRef); w=p->left; }
     w->color=p->color; p->color=1; if(w->left) w->left->color=1;
     rootRef=FUN_00421160(p,rootRef); break;
    }
   } else {
    Node* w=p->right;
    if(w->color==0) {
     w->color=1; w=p->right; p->color=0;
     Node* root=rootRef;
     p->right=w->left; if(w->left) w->left->parent=p;
     w->parent=p->parent;
     if(p==root) root=w; else if(p==p->parent->left) p->parent->left=w; else p->parent->right=w;
     w->left=p; p->parent=w; rootRef=root; w=p->right;
    }
    if ((!w->left || w->left->color==1) && (!w->right || w->right->color==1)) { w->color=0; x=p; p=p->parent; }
    else {
     if(!w->right || w->right->color==1) { w->left->color=1; w->color=0; rootRef=FUN_00421160(w,rootRef); w=p->right; }
     w->color=p->color; p->color=1; if(w->right) w->right->color=1;
     rootRef=FUN_004211B0(p,rootRef); break;
    }
   }
  } while (x != rootRef);
  if(x) x->color=1;
 }
}
}

// From src/ThirdParty_Fesl/0x00425EE0_FUN_00425EE0.cpp
// FUNCTION: 0x00425EE0
FeslEntry* __stdcall FUN_00425EE0(TagFieldOwner* owner) {
    int buffer[8];
    if (!ReadTxn(owner, buffer))
        return 0;

    FeslEntry** entry = PTR_PTR_00bf1094;
    while (*entry) {
        if (strcmp((*entry)->unk4, reinterpret_cast<char*>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00426B10_FUN_00426B10.cpp
// FUNCTION: 0x00426B10
int FeslContext::FUN_00426B10(FeslAddress* __restrict address, bool secure) {
    if (!proto) {
        return -202;
    }

    FeslContext* __restrict state = this;
    unsigned now = DAT_00BF1DD4.unk0->unk8(&DAT_00BF1DD4);
    DirtySDK::ProtoAriesRef* session = state->proto;
    state->connectTime = now;
    unsigned short port = address->port;
    int result = Connect(port, address->ip, session);
    if (secure) {
        DirtySDK::ProtoAriesSecure(reinterpret_cast<DirtySDK::ProtoAries*>(proto), 1);
    }
    return result;
}

// From src/ThirdParty_Fesl/0x00426F60_FUN_00426F60.cpp
// FUNCTION: 0x00426F60
void __fastcall FUN_00426F60(int* p)
{
    if (p[0x15]) ((ReleaseResource)&FUN_004226B0)((void*)p[0x15], 1);
    p[1]=0; p[0]=0; p[0xe]=0; p[0xf]=0; p[0x14]=0; p[0x15]=0; p[0x13]=0;
    p[8]=0; p[9]=0; memset(p+10,0,16);
    p[2]=0; p[3]=0; memset(p+4,0,16); p[0x16]=0;
}

// From src/ThirdParty_Fesl/0x004272A0_FUN_004272A0.cpp
// FUNCTION: 0x004272A0
void __stdcall FUN_004272A0(Receiver* receiver, int reasonCode, const char* message)
{
    const char* txnValue = DAT_00BF185C;
    receiver->FUN_0041FE20();
    receiver->unk18 = 0x66737973;
    receiver->FUN_00424690(DAT_00AE31D8, txnValue);
    const char* reason = reasonCode != 5 ? DAT_00ADFF52 : DAT_00AE3AEC;
    receiver->FUN_00424690(DAT_00AE2EF0, reason);
    receiver->FUN_00424690(DAT_00AE3AE4, message);
}

// From src/ThirdParty_Fesl/0x00427300_FUN_00427300.cpp
// FUNCTION: 0x00427300
void __stdcall FUN_00427300(Obj* p) {
    void* context = DAT_00bf1880;
    p->FUN_0041fe20();
    p->unk18 = 0x66737973;
    p->FUN_00424690("TXN", context);
}

// From src/ThirdParty_Fesl/0x00427330_FUN_00427330.cpp
// FUNCTION: 0x00427330
void __stdcall FUN_00427330(FeslTxn* txn) {
    int value = DAT_00BF1850;
    txn->FUN_0041fe20();
    txn->unk18 = 0x66737973;
    txn->FUN_00424690("TXN", value);
}

// From src/ThirdParty_Fesl/0x00427480_FUN_00427480.cpp
// FUNCTION: 0x00427480
void __cdecl FUN_00427480(void* value, FUN_00427090* context) {
    context->Call(value);
}

// From src/ThirdParty_Fesl/0x00427630_FUN_00427630.cpp
// FUNCTION: 0x00427630
int FeslAssert::FUN_00427630(const char* a,const char* b,int c) {
 int buffer[96];
 sprintf((char*)buffer,"assert '%.128s' at %.128s:%ld failed\n",a,b,c);
 output((char*)buffer);
 if (logger()->enabled(6,0,0)) {
  logger()->log(c,"",b,a,a);
 }
 if (unk8) unk8(a,b,c);
 return 0;
}

// From src/ThirdParty_Fesl/0x00427EC0_FUN_00427EC0.cpp
// FUNCTION: 0x00427EC0
FUN_00427EC0::FUN_00427EC0(ServiceHubImpl* owner) {
    Path* target = &path;
    target->components[0][0] = 0;
    target->components[1][0] = 0;
    target->components[2][0] = 0;
    target->FUN_00422E30("");
    hub = owner;
    count = 0;
    host90[0] = 0;
    hostD0[0] = 0;
    port114 = 0;
    port110 = 0;
}
