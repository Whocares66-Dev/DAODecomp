namespace GraphicsStructures {

class ObjectNodeWeaponBase {
public:
    int pad0[0x60];
};

class ObjectNodeWeapontrail : public ObjectNodeWeaponBase {
public:
    ObjectNodeWeapontrail(void* a, void* b);
    static void* operator new(unsigned size, void* p) { return p; }
    static void operator delete(void* p, void* q) {}
};

// FUNCTION: 0x005B1A00
void* ObjectNodeWeapontrail_Construct(void* mem, void* a, void* b) {
    return new (mem) ObjectNodeWeapontrail(a, b);
}

}
