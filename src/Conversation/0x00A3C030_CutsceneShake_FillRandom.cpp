// Candidate for 0x00A3C030 CutsceneShake_FillRandom.

int __cdecl rand();

// FUNCTION: 0x00A3C030
void __cdecl CutsceneShake_FillRandom(float* out, int count)
{
    int i = 0;
    if (0 < count) {
        do {
            int r = rand();
            int next = i + 1;
            out[i] = (float)((double)r / 16383.5 - 1.0);
            i = next;
        } while (i < count);
    }
}
