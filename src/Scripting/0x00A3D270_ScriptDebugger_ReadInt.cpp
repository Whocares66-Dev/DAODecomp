struct ScriptDebugger {
    int pad0[2];
    unsigned char* buf08;
    int ReadInt(int* pos, unsigned int* out);
};

// FUNCTION: 0x00A3D270
int ScriptDebugger::ReadInt(int* pos, unsigned int* out) {
    int result = 0;
    if (buf08[*pos] == 'i') {
        unsigned int b2 = *(const unsigned short*)(buf08 + *pos + 2) & 0xff;
        unsigned int v = b2;
        v += ((unsigned int)(int)((signed char*)buf08)[*pos + 1]) << 8;
        v = (v << 8) + buf08[*pos + 3];
        v = (v << 8) + buf08[*pos + 4];
        *out = v;
        *pos += 5;
        result = 1;
    }
    return result;
}


