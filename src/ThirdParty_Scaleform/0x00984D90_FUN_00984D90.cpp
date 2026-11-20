void __stdcall FUN_0090F000(char*, char*);
struct ScaleformObject { char* volatile data; void FUN_00984D90(ScaleformObject* other); };
// Compares the strings at offset 0x0C of the referenced objects.
// FUNCTION: 0x00984D90
void ScaleformObject::FUN_00984D90(ScaleformObject* other) {
    char* b = other->data;
    char* a = data;
    FUN_0090F000(a + 12, b + 12);
}
