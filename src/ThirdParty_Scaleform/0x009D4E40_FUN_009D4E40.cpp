struct GMatrix2D { float m[8]; void SetIdentity(); };
struct Render { void** vtable; };
struct ContextData { int pad[5]; Render* renderer; };
struct Context { ContextData* data; };
struct State { float value; int unk04[81]; void* unk148; };
struct Helper { void FUN_009D0350(int*, Context*, float, int); };
// Builds a transform and dispatches a rendering operation when its resource exists.
// FUNCTION: 0x009D4E40
void __fastcall FUN_009D4E40(State* self, void*, Context* context, Helper* helper, int arg3)
{
    if (self->unk148) {
        int result;
        GMatrix2D matrix;
        matrix.SetIdentity();
        helper->FUN_009D0350(&result, context, self->value, 0);
        Render* r = context->data->renderer;
        typedef void (__thiscall *Call)(Render*, void*, void*, int, void*, int, int, int);
        ((Call)r->vtable[25])(r, &self->unk04, self->unk148, 0, self->unk148, result, arg3, 0);
    }
}

