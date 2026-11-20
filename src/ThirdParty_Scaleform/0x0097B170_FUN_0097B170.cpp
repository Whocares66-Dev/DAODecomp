typedef void (__thiscall *Method)(void*);
typedef void* (__thiscall *Getter)(void*);

// Calls the object's slot 0x48 and then slot 0x0c on its result.
// FUNCTION: 0x0097B170
void __fastcall FUN_0097B170(void* object)
{
    void* result = ((Getter*)*(void**)object)[18](object);
    ((Method*)*(void**)result)[3](result);
}
