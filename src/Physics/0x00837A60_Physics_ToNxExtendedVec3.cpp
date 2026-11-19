namespace Physics {

// FUNCTION: 0x00837A60
double* ToNxExtendedVec3(double* __restrict out, const float* __restrict in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    return out;
}

}
