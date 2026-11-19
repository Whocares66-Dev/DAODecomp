int __cdecl atexit(void (__cdecl *func)(void));

class GeodesicSphere {
public:
    GeodesicSphere(int levels);
    ~GeodesicSphere();
    int unk0;
    int unk4;
};

class Physics {
public:
    static GeodesicSphere* GetGeodesicSphere();
};

// FUNCTION: 0x008187E0
GeodesicSphere* Physics::GetGeodesicSphere()
{
    static GeodesicSphere s_sphere(2);
    return &s_sphere;
}
