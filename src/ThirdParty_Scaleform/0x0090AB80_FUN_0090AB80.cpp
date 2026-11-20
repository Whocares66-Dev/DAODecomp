struct Object;
struct Operations { void (__fastcall *addref)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; Operations* unk8; };
void FUN_0090A570();
void fill_input_buffer();
void skip_input_data();
void jpeg_resync_to_restart();
namespace Stub { void NoOp(); }
struct Source { int unk0, unk4; void (*unk8)(); void (*unkC)(); void (*unk10)(); void (*unk14)(); void (*unk18)(); Object* unk1C; char unk20; };
// Initializes a JPEG source and retains its input object.
// FUNCTION: 0x0090AB80
Source* __fastcall FUN_0090AB80(Source* self, int, Object* input) {
 self->unk1C = 0;
 if (input) input->unk8->addref(input);
 if (self->unk1C) self->unk1C->unk8->release(self->unk1C, 0);
 self->unk1C = input;
 self->unk20 = 1;
 self->unk8 = FUN_0090A570;
 self->unkC = fill_input_buffer;
 self->unk10 = skip_input_data;
 self->unk14 = jpeg_resync_to_restart;
 self->unk18 = Stub::NoOp;
 self->unk4 = 0;
 self->unk0 = 0;
 return self;
}
