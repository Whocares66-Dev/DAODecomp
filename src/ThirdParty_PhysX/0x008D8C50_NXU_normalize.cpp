namespace NXU {

float FUN_008D8BF0(float* v);
int FID_conflict__wprintf(const char* fmt, ...);

// FUNCTION: 0x008D8C50
void normalize(float* out, float* v)
{
    float len = FUN_008D8BF0(v);
    if (len == 0.0f) {
        FID_conflict__wprintf("Cant normalize ZERO vector\n");
        len = 0.1f;
    }
    float inv = 1.0f / len;
    out[0] = v[0] * inv;
    out[1] = v[1] * inv;
    out[2] = v[2] * inv;
}

}
