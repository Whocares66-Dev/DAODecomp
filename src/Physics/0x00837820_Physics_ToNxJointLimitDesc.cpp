namespace Physics {
float* ToNxJointLimitDesc(float* out, const float* in);
}

// FUNCTION: 0x00837820
float* Physics::ToNxJointLimitDesc(float* out, const float* in)
{
    for (int i = 2; i >= 0; --i)
        out[i] = in[i];
    return out;
}
