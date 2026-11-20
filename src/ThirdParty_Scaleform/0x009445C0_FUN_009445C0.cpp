class GFxShapeBase {
public:
    void vfunction13(void* out);
};

// FUNCTION: 0x009445C0
void GFxShapeBase::vfunction13(void* out) {
    unsigned* words = static_cast<unsigned*>(out);
    words[1] = 0;
    words[2] = 0;
    words[0x48 / 4] = 0;
    words[0x4c / 4] = 0;
}
