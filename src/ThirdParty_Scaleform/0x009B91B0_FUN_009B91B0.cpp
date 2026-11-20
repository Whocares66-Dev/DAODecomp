class GASBooleanObject {
public:
    char pad0[0x30];
    unsigned char unk30;
    void vfunction3(unsigned char* __restrict out);
};
// Copies the Boolean value into an output value.
// FUNCTION: 0x009B91B0
void GASBooleanObject::vfunction3(unsigned char* __restrict out) {
    unsigned char value = unk30;
    out[0] = 2;
    out[4] = value;
}
