#include <string.h>

#pragma pointers_to_members(full_generality, multiple_inheritance)

struct Service;
struct Context;

// The caller also uses this object through DAT_00C1D9E4.
typedef struct {
    char pad0[4];
    Service* service;
    char pad8[0xEC];
    Context* context;

    void FUN_00430100();
    void FUN_00430210();
    void FUN_0041E3B0(int, void*);
} FeslManager;

typedef void (FeslManager::*Member)(int, void*);

struct Callback;
void FUN_00431FA0(Callback*, int, void*);

struct Callback {
    void (*invoke)(Callback*, int, void*);
    FeslManager* object;
    unsigned words[4];

    __forceinline Callback(FeslManager* target, const void* member, unsigned size) {
        memset(words, 0, sizeof(words));
        object = target;
        invoke = FUN_00431FA0;
        memcpy(words, member, size);
    }
};

struct Service {
    virtual void vf00();
    virtual void vf04(const char* host, int port, const Callback*);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(const char*, const char*, int port, const Callback*);
};

struct Handler {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int, int*);
};

struct Context {
    char pad0[0x33C0];
    Handler* handler;
};

struct Source {
    virtual void vf00();
    virtual const char* vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual const char* vf3C();
    virtual int vf40();
};

struct Manager {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Source* vf0C();
};

struct Other {
    char* FUN_00431850();
};

extern Manager* DAT_00C1DA08;
extern Other* DAT_00C1DA20;

// Starts a connection using the configured host and port or the fallback connection settings.
// FUNCTION: 0x00430210
void FeslManager::FUN_00430210() {
    FUN_00430100();
    context->handler->vf08(1, 0);

    Source* source = DAT_00C1DA08->vf0C();
    const char* host = source->vf3C();
    int port = source->vf40();
    if (*host) {
        if (port <= 0)
            port = 14300;
        Member method = &FeslManager::FUN_0041E3B0;
        Callback callback(this, &method, sizeof(method));
        service->vf04(host, port, &callback);
    } else {
        char* settings = DAT_00C1DA20->FUN_00431850();
        Member method = &FeslManager::FUN_0041E3B0;
        Callback callback(this, &method, sizeof(method));
        Service* connection = service;
        connection->vf10(source->vf04(), settings + 0x44A, port, &callback);
    }
}
