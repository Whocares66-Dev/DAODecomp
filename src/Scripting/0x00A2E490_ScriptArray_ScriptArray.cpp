void* __cdecl operator_new(unsigned int size);

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(void* source);
};
}

class ScriptArrayRef {
public:
    void* elements;
    int unk4;
    ScriptArrayRef(void* vec);
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;
    ScriptArray(void* objectVector);
};

// FUNCTION: 0x00A2E490
ScriptArray::ScriptArray(void* objectVector)
{
    tag = 0x43;
    ref = new ScriptArrayRef(new std::vector<int>(objectVector));
}
