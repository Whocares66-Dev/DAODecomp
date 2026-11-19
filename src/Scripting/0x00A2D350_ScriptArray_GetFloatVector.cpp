// Candidate for 0x00A2D350 ScriptArray::GetFloatVector.

struct ScriptArrayRef {
    void* elements;
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;

    void* GetFloatVector();
};

// FUNCTION: 0x00A2D350
void* ScriptArray::GetFloatVector()
{
    if (tag == 0x41 && ref != 0) {
        return ref->elements;
    }
    return 0;
}
