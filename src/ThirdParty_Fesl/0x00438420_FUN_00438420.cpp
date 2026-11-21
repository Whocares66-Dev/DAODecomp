#include <string.h>

struct Callback;
struct __single_inheritance FUN_0043E110_Class;
typedef void (FUN_0043E110_Class::*Method)(int, int);
void FUN_00437B40(Callback*, int, int);

struct MethodBinding {
    FUN_0043E110_Class* object;
    Method method;

    __forceinline MethodBinding(FUN_0043E110_Class* target, Method member)
    {
        method = member;
        object = target;
    }
};

struct Callback {
    void (*invoke)(Callback*, int, int);
    struct {
        FUN_0043E110_Class* object;
        unsigned methodWords[4];
    } storage;

    __forceinline Callback(FUN_0043E110_Class* target, Method method)
        : invoke(FUN_00437B40) {
        memset(storage.methodWords, 0, sizeof(storage.methodWords));
        MethodBinding binding(target, method);
        memcpy(&storage, &binding, sizeof(binding));
    }
};

struct FUN_00420FF0 {
    bool Add(int status, Callback callback, unsigned context);
};

struct FUN_00438420_Class {
    char pad0[0x33d4];
    FUN_00420FF0 callbacks;
    void FUN_00438420(int status, FUN_0043E110_Class* target, Method method, unsigned context);
};

// Registers a status and a bound two-argument callback with the callback list.
// FUNCTION: 0x00438420
void FUN_00438420_Class::FUN_00438420(int status, FUN_0043E110_Class* target, Method method, unsigned context) {
    callbacks.Add(status, Callback(target, method), context);
}
