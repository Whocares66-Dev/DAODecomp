// Candidate for 0x004D5950 WorldDatabase::AddObjectRef.

class WorldDatabase {
public:
    static bool __stdcall AddObjectRef(void* object, int unused);
};

class RefCounted {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void AddRef();
};

// FUNCTION: 0x004D5950
bool __stdcall WorldDatabase::AddObjectRef(void* object, int unused)
{
    ((RefCounted*)object)->AddRef();
    return true;
}
