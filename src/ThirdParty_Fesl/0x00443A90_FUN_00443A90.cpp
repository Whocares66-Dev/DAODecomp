typedef struct { int pad[3]; void* value; void FUN_00442330(void* value); } Unnamed;
void __fastcall FUN_00425580(unsigned char* self);

// Calls the virtual accessor, processes its field, and resets the returned object.
// FUNCTION: 0x00443A90
void __fastcall FUN_00443A90(void* self)
{
    typedef unsigned char* (__thiscall *Accessor)(void*);
    unsigned char* object = (*(Accessor**)self)[1](self);
    Unnamed* field = (Unnamed*)(object + 0xe0);
    field->FUN_00442330(field->value);
    FUN_00425580(object);
}



