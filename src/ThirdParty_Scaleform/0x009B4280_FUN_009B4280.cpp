struct Control { const char* text; int unk4; int unk8; int refs; void FUN_009802B0(); };
struct Owner { Control* control; void FUN_009807E0(const char* text); };
struct Source { void FUN_00983980(Control** out, Control* value, int flags); };
struct GASStringObject { int pad0[12]; Owner owner; void vfunction2(Control* value, Source* source); };
// Converts a string, assigns it to the object, and releases the temporary reference.
// FUNCTION: 0x009B4280
void GASStringObject::vfunction2(Control* value, Source* source) {
 source->FUN_00983980(&value, value, -1);
 owner.FUN_009807E0(value->text);
Control* current=value; int* p=&current->refs; --current->refs; if (*p == 0) current->FUN_009802B0();
}
