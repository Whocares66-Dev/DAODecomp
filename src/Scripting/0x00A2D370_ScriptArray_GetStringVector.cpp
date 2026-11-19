// Candidate for 0x00A2D370 ScriptArray::GetStringVector.

class ScriptArrayRef {
public:
    void* elements;
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;
    void* GetStringVector();
};

// FUNCTION: 0x00A2D370
void* ScriptArray::GetStringVector()
{
    if (tag == 0x42 && ref != 0) {
        return ref->elements;
    }
    return 0;
}
