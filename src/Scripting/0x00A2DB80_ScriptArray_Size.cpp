struct ScriptArrayRef {
    void* elements;
};

class ScriptArray {
public:
    int tag;
    ScriptArrayRef* ref;
    void* GetIntVector();
    void* GetFloatVector();
    void* GetStringVector();
    void* GetObjectVector();
    void* GetResourceVector();
    void* GetStructureVector();
    int Size();
};

// FUNCTION: 0x00A2DB80
int ScriptArray::Size()
{
    int* p;
    switch (tag) {
    case 0x40:
        p = (int*)GetIntVector();
        return (p[1] == 0) ? 0 : (p[2] - p[1]) >> 2;
    case 0x41:
        p = (int*)GetFloatVector();
        break;
    case 0x43:
        p = (int*)GetObjectVector();
        break;
    case 0x42:
        p = (int*)GetStringVector();
        break;
    case 0x44:
        p = (int*)GetResourceVector();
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
        p = (int*)GetStructureVector();
        break;
    default:
        return 0;
    }
    int n = p[1];
    if (n != 0) {
        return (p[2] - n) >> 2;
    }
    return 0;
}
