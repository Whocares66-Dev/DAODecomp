struct Unknown {
    float m0;
    float m1;
    float m2;
    float m3;
    float m4;
    float m5;
    float m6;
    float m7;
    void Update(float* p);
};

// Updates the paired float fields using the supplied eight-float values.
// FUNCTION: 0x00978FC0
void Unknown::Update(float* p) {
    m1 = p[1] * m0 + m1;
    m3 = p[3] * m2 + m3;
    m5 = p[5] * m4 + m5;
    m7 = p[7] * m6 + m7;
    m0 = p[0] * m0;
    m2 = p[2] * m2;
    m4 = p[4] * m4;
    m6 = p[6] * m6;
}

