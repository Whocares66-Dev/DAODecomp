struct GASFunctionObject {
    void* data[0x14];
    void* vfunction15(void* object);
};
struct GASObject {
    void Dispatch(GASFunctionObject* object, int zero);
};

// Forwards to the argument object's Dispatch with this adjusted back 0x10.
// FUNCTION: 0x00980DE0
void* GASFunctionObject::vfunction15(void* object) {
    ((GASObject*)object)->Dispatch((GASFunctionObject*)((char*)this - 16), 0);
    return object;
}
