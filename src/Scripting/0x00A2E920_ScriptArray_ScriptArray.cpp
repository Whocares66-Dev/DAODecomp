#include <windows.h>

struct ScriptElemA { int v; };
struct ScriptElemB { int v; };

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    int pad[4];
};
}

class ScriptArrayRef {
public:
    ScriptArrayRef(void* vector);
    void* elements;
    int pad[1];
};

class ScriptArray {
public:
    ScriptArray(int type);
    int tag;
    ScriptArrayRef* ref;
};

void* operator_new(unsigned int size);

// FUNCTION: 0x00A2E920
ScriptArray::ScriptArray(int type)
{
    tag = type;
    ref = 0;
    ScriptArrayRef* r;
    switch (type) {
    case 0x40:
        r = new ScriptArrayRef(new std::vector<unsigned int>(0));
        break;
    case 0x41:
        r = new ScriptArrayRef(new std::vector<float>(0));
        break;
    case 0x43:
        r = new ScriptArrayRef(new std::vector<ScriptElemA>(0));
        break;
    case 0x42:
        r = new ScriptArrayRef(new std::vector<ScriptElemB>(0));
        break;
    case 0x44:
        r = new ScriptArrayRef(new std::vector<ScriptElemB>(0));
        break;
    default:
        return;
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        r = new ScriptArrayRef(new std::vector<ScriptElemB>(0));
        break;
    }
    ref = r;
}
