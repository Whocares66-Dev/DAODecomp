struct ScriptArrayRef {
    void* elements;
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;
    void* GetStructureVector();
};

// FUNCTION: 0x00A2D3D0
void* ScriptArray::GetStructureVector()
{
    if (ref != 0 && (tag == 0x50 || tag == 0x51 || tag == 0x52 || tag == 0x53 ||
                     tag == 0x54 || tag == 0x55 || tag == 0x56 || tag == 0x57 ||
                     tag == 0x58 || tag == 0x59)) {
        return ref->elements;
    }
    return 0;
}
