class GFxResource {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2(void* out);
};

// FUNCTION: 0x00910080
void GFxResource::vfunction2(void* out) {
    int* values = static_cast<int*>(out);
    values[0] = 0;
    values[1] = 0;
}
