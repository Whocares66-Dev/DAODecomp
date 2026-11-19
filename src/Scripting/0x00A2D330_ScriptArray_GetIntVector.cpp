// Candidate for 0x00A2D330 ScriptArray::GetIntVector.

struct ScriptArrayRef {
    void* elements;
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;
    void* GetIntVector();
};

// FUNCTION: 0x00A2D330
void* ScriptArray::GetIntVector()
{
    if (tag == 0x40 && ref != 0) {
        return ref->elements;
    }
    return 0;
}
