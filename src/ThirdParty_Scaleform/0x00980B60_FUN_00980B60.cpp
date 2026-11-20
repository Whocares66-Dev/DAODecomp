class GASCFunctionObject {
public:
    int vfunction7(void* value, int unused);
};

// FUNCTION: 0x00980B60
int GASCFunctionObject::vfunction7(void* value, int unused) {
    return *(int*)((char*)value + 0x18);
}
