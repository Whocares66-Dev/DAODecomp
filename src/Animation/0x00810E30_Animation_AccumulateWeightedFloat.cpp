namespace Animation {
void __stdcall AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight);
}

// FUNCTION: 0x00810E30
void __stdcall Animation::AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight)
{
    *accum = *accum * *totalWeight;
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    *accum = (*accum + *value * weight) / sum;
}
