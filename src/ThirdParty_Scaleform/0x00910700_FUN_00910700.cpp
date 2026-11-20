struct Resource { virtual void unused(); virtual int load(int); };
struct Context { char pad[0x2c]; Resource* resource; };
struct Stream { char pad[0x10]; int value; };
struct State { char pad0[0x18]; Context* context; char log[0x14]; Stream stream; char pad44[0x270]; int result; char pad2b8[0x58]; Stream* streamPtr; };
struct Input { int pad[2]; int count; };
void FUN_00910580(char*, const char*, ...);
void __fastcall FUN_00915D30(Stream*);
// Loads JPEG data through the installed JPEG system when input is present.
// FUNCTION: 0x00910700
void __stdcall FUN_00910700(State* state, Input* input) {
    Resource* resource = state->context->resource;
    if (!resource) {
        FUN_00910580(state->log, "Error: Jpeg System is not installed - can't load jpeg image data\n");
        return;
    }
    if (input->count > 0) {
        Stream* stream = state->streamPtr;
        if (!stream) stream = &state->stream;
        FUN_00915D30(stream);
        int value = stream->value;
        state->result = resource->load(value);
    }
}

