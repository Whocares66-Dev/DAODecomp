namespace DirtySDK {
void CryptArc4Init(void* state, const unsigned char* key, int length, int drop);
// FUNCTION: 0x0044EDB0
int ProtoAriesSecureInit(unsigned int* state, const unsigned char* key) {
    *state = 0;
    if (key) {
        *state = 1;
        state[1] = 0;
        CryptArc4Init((char*)state + 0x10a, key, 0x10, -1);
        CryptArc4Init(state + 2, key + 0x10, 0x10, -1);
    }
    return *state;
}
}
