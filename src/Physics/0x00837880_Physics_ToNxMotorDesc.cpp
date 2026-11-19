struct NxMotorIn {
    float x;
    float y;
    unsigned char flag;
};

struct NxMotorOut {
    float x;
    float y;
    unsigned int flag;
};

// FUNCTION: 0x00837880
void* __cdecl ToNxMotorDesc(void* __restrict out, void* __restrict in)
{
    NxMotorOut* o = (NxMotorOut*)out;
    const NxMotorIn* i = (const NxMotorIn*)in;
    o->y = i->y;
    o->x = i->x;
    o->flag = i->flag;
    return out;
}
