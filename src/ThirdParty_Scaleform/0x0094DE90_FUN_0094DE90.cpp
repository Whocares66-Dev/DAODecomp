// The caller passes GFxMovieRoot's unnamed queue subobject at +0xF8.
struct GFxMovieRoot {
    int pad0[0xF8 / 4];
    struct {
        void FUN_0094DCF0(unsigned short, unsigned char, int, unsigned char, unsigned char);
        // Enqueues a key event with the fixed options 0 and 1.
        // FUNCTION: 0x0094DE90
        __declspec(noinline) void FUN_0094DE70(unsigned short a, unsigned char b, unsigned char c) {
            FUN_0094DCF0(a, b, 0, 0, c);
        }
    } unkF8;
};
void EmitQueueWrapper(GFxMovieRoot* root, unsigned short a, unsigned char b, unsigned char c) {
    root->unkF8.FUN_0094DE70(a, b, c);
}
