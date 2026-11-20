// Tests whether four paired scale and offset values are identity.
// FUNCTION: 0x009790A0
int __fastcall FUN_009790A0(float* p)
{
    return p[0] == 1.0f && p[2] == 1.0f && p[4] == 1.0f && p[6] == 1.0f &&
           p[1] == 0.0f && p[3] == 0.0f && p[5] == 0.0f && p[7] == 0.0f;
}
