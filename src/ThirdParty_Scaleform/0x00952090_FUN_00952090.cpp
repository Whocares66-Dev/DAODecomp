struct Ref { int pad[3]; int count; };
struct Object;
struct Interface { void (__thiscall *AddRef)(Object*); };
struct Object { int pad[2]; Interface* iface; };
struct Tail { void FUN_00980E00(void*, int); };
struct Data { Object* object; int* count; int tail; };
struct Input { Ref** ref; Data* data; };
struct Output { Ref* ref; Object* object; int* count; Tail tail; };
// Copies references and initializes the trailing data from the input.
// FUNCTION: 0x00952090
Output* __fastcall FUN_00952090(Output* self, void*, Input* in) {
    self->ref = *in->ref;
    ++self->ref->count;
    Data* data = in->data;
    if (data->object) data->object->iface->AddRef(data->object);
    self->object = data->object;
    int* count = data->count;
    if (count) ++*count;
    self->count = data->count;
    self->tail.FUN_00980E00(&data->tail, 0);
    return self;
}

