class GASNumberObject {
public:
    int pad0[12];
    double value;
    void vfunction3(unsigned char* __restrict out);
};

// FUNCTION: 0x009B2C80
void GASNumberObject::vfunction3(unsigned char* __restrict out) {
    *(double*)(out + 4) = value;
    *out = 3;
}

