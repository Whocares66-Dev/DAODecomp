// Candidate for 0x00A2E5B0 ScriptArray::ScriptArray. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(void* other);
};
}

class ScriptArrayRef {
public:
    int pad[2];
    ScriptArrayRef(void* vector);
};

class ScriptArray {
public:
    ScriptArray(void* stringVector);
    int tag;
    ScriptArrayRef* ref;
};

// FUNCTION: 0x00A2E5B0
ScriptArray::ScriptArray(void* stringVector)
{
    tag = 0x42;
    ref = new ScriptArrayRef(new std::vector<unsigned int>(stringVector));
}
