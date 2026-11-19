namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    int pad[4];
};
}

class ScriptArrayRef {
public:
    ScriptArrayRef(std::vector<unsigned int>* vec);
    void* elements;
    int unk4;
};

class ScriptArray {
public:
    ScriptArray(void* intVector);
    int tag;
    ScriptArrayRef* ref;
};

// FUNCTION: 0x00A2E3E0
ScriptArray::ScriptArray(void* intVector)
{
    tag = 0x40;
    ref = new ScriptArrayRef(new std::vector<unsigned int>(*(std::vector<unsigned int>*)intVector));
}
