class GASBooleanObject {
public:
    int pad0[8];
    unsigned char value;
    const char* vfunction2(int unused);
};

// FUNCTION: 0x009B9170
const char* GASBooleanObject::vfunction2(int unused)
{
    return value ? "true" : "false";
}
