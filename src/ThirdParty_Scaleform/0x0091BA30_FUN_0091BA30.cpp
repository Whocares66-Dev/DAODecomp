#include "GFxResource.h"

class GFxMovieDefImpl;

struct Binding {
    char pad0[0x20];
    GFxMovieDefImpl* movie;
};

struct ResourceRef {
    int type;
    GFxResource* resource;

    GFxResource* FUN_009181E0(Binding* localBinding, Binding** binding);
};

struct Key {
    unsigned value;
    Key(const Key& other) : value(other.value) {}
};

struct ResourceTable {
    bool FUN_0091A880(ResourceRef* ref, Key id);
};

struct GFxMovieDataDef {

    char pad0[0x1c];
    ResourceTable* load;
};

struct Result {
    GFxResource* resource;
    GFxMovieDefImpl* movie;
};

// Grouping the two stack arguments lets VC8 reuse the output pointer's slot for the binding.
struct LookupArguments {
    Result* output;
    Key id;
};

class GFxMovieDefImpl : public GFxResource {
public:
    struct BindTaskData {
        char pad0[0x10];
        GFxMovieDataDef* data;
        char pad14[8];
        Binding binding;
    };

    char pad0C[0x10];
    BindTaskData* bind;
    Result* FUN_0091BA30(LookupArguments args);
};

__forceinline ResourceTable* prepare(
    GFxMovieDataDef* data, ResourceRef& ref, Result& result)
{
    ResourceTable* load = data->load;
    ref.type = 0;
    ref.resource = 0;
    result.resource = 0;
    result.movie = 0;
    return load;
}

__forceinline bool find(GFxMovieDataDef* data, ResourceRef& ref, Result& result, Key id)
{
    return prepare(data, ref, result)->FUN_0091A880(&ref, id);
}

// Looks up a character resource by ID and returns it with the movie that owns its binding.
// FUNCTION: 0x0091BA30
Result* GFxMovieDefImpl::FUN_0091BA30(LookupArguments args)
{
    Result& result = *args.output;
    ResourceRef ref;
    if (find(bind->data, ref, result, args.id)) {
        Binding* binding;
        BindTaskData* task = bind;
        GFxResource* resource = ref.FUN_009181E0(&task->binding, &binding);
        if (resource && (resource->GetResourceTypeCode() & 0x8000)) {
            result.movie = binding->movie;
            result.resource = resource;
        }
    }
    if (!ref.type && ref.resource)
        ref.resource->Release();
    return &result;
}
