int FUN_00930E00();
struct ScaleformObject { int pad[3]; int refCount; };
struct ScaleformTable { ScaleformObject** vtable; };
// Returns the indexed Scaleform object and increments its reference count.\n// FUNCTION: 0x00930FB0
ScaleformObject** __stdcall FUN_00930FB0(ScaleformObject** out, ScaleformTable* table)
{
    ScaleformObject* object = table->vtable[FUN_00930E00() + 4];
    ++object->refCount;
    *out = object;
    return out;
}
