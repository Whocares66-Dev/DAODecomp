extern const double DAT_00B57368;
class FxFaceState { public: void GetRange(float*, float*); char pad[0x20]; };
// Aggregates the ranges of the contained face states.
// FUNCTION: 0x00A0C7E0
void __fastcall FUN_00A0C7E0(int* self)
{
    *(float*)&self[6] = 3.4028234663852886e+38f;
    *(float*)&self[7] = 1.1754943508222875e-38f;
    float low = 0.0f, high = 0.0f;
    unsigned count = self[5];

    for (unsigned i = 0; i < count; ++i) {
        ((FxFaceState*)((char*)self[3] + i * 0x20))->GetRange(&low, &high);
        float a = low < *(float*)&self[6] ? low : *(float*)&self[6];
        *(float*)&self[6] = a;
        float b = high > *(float*)&self[7] ? high : *(float*)&self[7];
        *(float*)&self[7] = b;
    }
    if (*(float*)&self[6] == 3.4028234663852886e+38 && *(float*)&self[7] == DAT_00B57368) {
        *(float*)&self[6] = 0.0f;
        *(float*)&self[7] = 1.0f;
    }
}



