class ScriptArrayRef {
public:
    void* elements;
    int* refCount;
    ScriptArrayRef(void* vector);
};
void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x00A2DFD0
ScriptArrayRef::ScriptArrayRef(void* vector) : elements(vector) {
    try {
    int* p = (int*)operator_new(4);
    if (p != 0) *p = 1;
    else p = 0;
    refCount = p;
} catch (...) { throw; }
}

