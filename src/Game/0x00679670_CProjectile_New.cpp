struct CCObject {
    CCObject(int a, int b);
    virtual ~CCObject();
};

struct CProjectile : CCObject {
    CProjectile();
    virtual ~CProjectile();
    virtual void f3();
    static void* New();

    char pad0[0x510 - 4];
};

// FUNCTION: 0x00679670
void* CProjectile::New()
{
    return new CProjectile();
}
