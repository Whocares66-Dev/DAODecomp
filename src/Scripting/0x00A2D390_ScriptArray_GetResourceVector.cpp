// Candidate for 0x00A2D390 ScriptArray::GetResourceVector.

struct ScriptArrayRef {
    void* elements;
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;
    void* GetResourceVector();
};

// FUNCTION: 0x00A2D390
void* ScriptArray::GetResourceVector()
{
    if (tag == 0x44 && ref != 0) {
        return ref->elements;
    }
    return 0;
}
