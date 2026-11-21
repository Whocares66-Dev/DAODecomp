#include <string.h>

#pragma pointers_to_members(full_generality, multiple_inheritance)
class OnlineFeatures;
typedef void (OnlineFeatures::*MemberCallback)(void*, int);

struct FeslFields;
struct Callback;
void FUN_00431FA0(Callback*, void*, int);

struct Payload {
    unsigned words[4];
};
struct Callback {
    void (*fn)(Callback*, void*, int);
    OnlineFeatures* context;
    Payload payload;
    __forceinline Callback(OnlineFeatures* p, MemberCallback method) {
        context = p;
        memset(&payload, 0, sizeof(payload));
        Payload source;
        memcpy(&source, &method, sizeof(method));
        source.words[2] = payload.words[2];
        source.words[3] = payload.words[3];
        fn = FUN_00431FA0;
        memcpy(&payload, &source, sizeof(payload));
    }
};

struct FUN_00433700_Class {
    virtual void unk0();
    virtual void unk4();
    virtual void invoke(FeslFields*, const Callback&, int, int);
    void FUN_00433700(FeslFields*, OnlineFeatures*, MemberCallback, int, int);
};

// Wraps the context and member callback and forwards the request to virtual slot 2.
// FUNCTION: 0x00433700
void FUN_00433700_Class::FUN_00433700(FeslFields* request, OnlineFeatures* context,
        MemberCallback method, int flags, int timeout) {
    Callback callback(context, method);
    invoke(request, callback, flags, timeout);
}
