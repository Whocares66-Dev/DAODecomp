#include <string.h>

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
