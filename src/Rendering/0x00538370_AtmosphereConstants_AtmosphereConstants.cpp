class AtmosphereSky {
public:
    void SetDefaults(int preset);
};

struct AtmosphereVec4 {
    float x, y, z, w;
    AtmosphereVec4() : x(0.0), y(0.0), z(0.0), w(1.0) {}
};

class AtmosphereConstants {
public:
    AtmosphereConstants(void* owner);
    void* operator=(void* source);
    char pad0[0x84];
    int unk84;
    int pad88[2];
    AtmosphereVec4 v90, va0, vb0, vc0, vd0, ve0, vf0, v100, v110;
    int pad120[16];
    AtmosphereVec4 v160;
    void* unk170;
};

// FUNCTION: 0x00538370
AtmosphereConstants::AtmosphereConstants(void* owner) {
    unk170 = owner;
    ((AtmosphereSky*)this)->SetDefaults(2);
}
