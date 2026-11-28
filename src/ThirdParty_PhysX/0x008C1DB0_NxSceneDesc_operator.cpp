// NxSceneDesc::operator= : member-wise copy.
struct NxSceneDesc
{
    float g0, g1, g2;
    int u0c, u10, u14, u18, u1c, u20, u24, u28;
    float f2c;
    int u30, u34, u38, u3c, u40, u44, u48, u4c, u50, u54, u58, u5c, u60, u64, u68, u6c, u70, u74, u78, u7c, u80, u84,
        u88, u8c, u90, u94, u98, u9c, ua0;

    NxSceneDesc &operator=(const NxSceneDesc &o);
};

// FUNCTION: 0x008C1DB0
NxSceneDesc &NxSceneDesc::operator=(const NxSceneDesc &o)
{
    g0 = o.g0;
    g1 = o.g1;
    g2 = o.g2;
    u0c = o.u0c;
    u10 = o.u10;
    u14 = o.u14;
    u18 = o.u18;
    u1c = o.u1c;
    u20 = o.u20;
    u24 = o.u24;
    u28 = o.u28;
    f2c = o.f2c;
    u30 = o.u30;
    u34 = o.u34;
    u38 = o.u38;
    u3c = o.u3c;
    u40 = o.u40;
    u44 = o.u44;
    u48 = o.u48;
    u4c = o.u4c;
    u50 = o.u50;
    u54 = o.u54;
    u58 = o.u58;
    u5c = o.u5c;
    u60 = o.u60;
    u64 = o.u64;
    u68 = o.u68;
    u6c = o.u6c;
    u70 = o.u70;
    u74 = o.u74;
    u78 = o.u78;
    u7c = o.u7c;
    u80 = o.u80;
    u84 = o.u84;
    u88 = o.u88;
    u8c = o.u8c;
    u90 = o.u90;
    u94 = o.u94;
    u98 = o.u98;
    u9c = o.u9c;
    ua0 = o.ua0;
    return *this;
}
