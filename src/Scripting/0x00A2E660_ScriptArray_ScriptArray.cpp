void* operator new(unsigned int size);

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(const vector& other);
    vector(const T* first, const T* last);
    vector(void* other);
};
}

class ScriptArrayRef {
public:
    void* elements;
    int unk4;
    ScriptArrayRef(void* vector);
};

class ScriptArray {
public:
    ScriptArray(int structureType, void* vector);
    int tag;
    ScriptArrayRef* ref;
    void* GetIntVector();
};

// FUNCTION: 0x00A2E660
ScriptArray::ScriptArray(int structureType, void* vector)
{
    tag = structureType + 0x50;
    ref = new ScriptArrayRef(new std::vector<unsigned int>(vector));
}
