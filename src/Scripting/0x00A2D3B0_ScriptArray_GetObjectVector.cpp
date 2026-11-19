// Candidate for 0x00A2D3B0 ScriptArray::GetObjectVector.

struct ScriptArrayRef {
    void* elements;
};

class ScriptArray {
public:
    void* GetObjectVector();
    int tag;
    ScriptArrayRef* ref;
};

// FUNCTION: 0x00A2D3B0
void* ScriptArray::GetObjectVector()
{
    if (tag == 0x43 && ref != 0) {
        return ref->elements;
    }
    return 0;
}
