// Destructor body of GFxFontResource: notifies listeners and releases members.
struct GFxFontResource;
struct Listener { virtual void v0(); virtual void Notify(GFxFontResource* r); };
struct ListenerArray { Listener** data; unsigned size; };
struct Owner { virtual void v0(); virtual void v1(); virtual void Release(void* p); };
struct Fn { void* pad[1]; void (__fastcall *fn)(void* self, int); };
struct Ref { int pad[2]; Fn* tbl; };

struct GFxResource { virtual ~GFxResource() {} int unk4, unk8; };
struct GFxFontResource : GFxResource {
    Ref* r0C;
    Ref* r10;
    int pad14;
    Owner* owner;
    void* ownerArg;
    bool isArray;
    union { ListenerArray* arr; Listener* one; };
    ~GFxFontResource() throw();
};

// FUNCTION: 0x0095E960
GFxFontResource::~GFxFontResource() throw()
{
    if (isArray) {
        for (unsigned i = 0; i < arr->size; i++)
            arr->data[i]->Notify(this);
    } else if (one) {
        one->Notify(this);
    }
    if (owner) owner->Release(ownerArg);
    if (r10) r10->tbl->fn(r10, 0);
    if (r0C) r0C->tbl->fn(r0C, 0);
}
