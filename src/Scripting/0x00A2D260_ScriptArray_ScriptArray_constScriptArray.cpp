struct ScriptArrayRef {
    void* elements;
    int* refCount;

    __forceinline ScriptArrayRef(const ScriptArrayRef& other)
        : elements(other.elements), refCount(other.refCount)
    {
        ++*refCount;
    }
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;

    ScriptArray(const ScriptArray& other);
};

// FUNCTION: 0x00A2D260
ScriptArray::ScriptArray(const ScriptArray& other)
{
    if (&other == 0) {
        tag = 0x40;
        ref = 0;
        return;
    }

    tag = other.tag;
    switch (tag) {
    case 0x40:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x41:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x43:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x42:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    case 0x44:
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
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
        if (other.ref != 0)
            ref = new ScriptArrayRef(*other.ref);
        else
            ref = 0;
        break;
    }
}
