struct FeslObject {
    int pad[44];
    int unkB0;
    int unkB4;
    unsigned char unkB8;

    unsigned char FUN_00420B40(unsigned int* out);
};

// Copies the two stored words to out when the status byte is set, then returns it.
// FUNCTION: 0x00420B40
unsigned char FeslObject::FUN_00420B40(unsigned int* out)
{
    if (out != 0 && unkB8 != 0) {
        out[0] = unkB0;
        out[1] = unkB4;
    }
    return unkB8;
}


