namespace OC3Ent { class Face { public: static void FxFree(void*, int); }; }
// Releases and clears each allocated buffer in the range.
// FUNCTION: 0x00A15960
void FUN_00A15960(int begin, int end)
{
    if (begin != end) {
        int* p = (int*)(begin + 8);
        do {
            if (begin != 0) {
                OC3Ent::Face::FxFree((void*)p[-1], p[0] * 4);
                p[-1] = 0;
                p[1] = 0;
                p[0] = 0;
            }
            begin += 0x10;
            p += 4;
        } while (begin != end);
    }
}
