namespace DirtySDK {
struct ProtoAriesSecureState { int unk0; int unk4; int state[256]; };
void CryptArc4Apply(int* state, void* data, int length);
// FUNCTION: 0x0044EE00
void ProtoAriesSecureDecrypt(ProtoAriesSecureState* state, void* data, int length) {
    if (state->unk0 != 0) {
        CryptArc4Apply(state->state, data, length);
        state->unk4 = 1;
    }
}
}
