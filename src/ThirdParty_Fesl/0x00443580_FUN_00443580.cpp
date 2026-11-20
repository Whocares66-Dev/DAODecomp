namespace FESL {
void FUN_00443210();
struct Object {
    Object* Destroy(unsigned char flags);
};
void Free(void* p, int size);
}

// Runs FUN_00443210, then frees this allocation when flags bit 0 is set.
// FUNCTION: 0x00443580
FESL::Object* FESL::Object::Destroy(unsigned char flags)
{
    FUN_00443210();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x130);
    return this;
}
