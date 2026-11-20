namespace OC3Ent { class Face { public: static void FxFree(void*, int); }; }
// Releases and clears each allocated buffer in the range.
// FUNCTION: 0x00A1AB80
void FUN_00A1AB80(int begin, int end)
{
    if (begin != end) {
        int* p = (int*)(begin + 0x0c);
        do {
            if (begin != 0) {
                OC3Ent::Face::FxFree((void*)p[-1], p[0] * 4);
                p[-1] = 0;
                p[1] = 0;
                p[0] = 0;
            }
            begin += 0x14;
            p += 5;
        } while (begin != end);
    }
}
