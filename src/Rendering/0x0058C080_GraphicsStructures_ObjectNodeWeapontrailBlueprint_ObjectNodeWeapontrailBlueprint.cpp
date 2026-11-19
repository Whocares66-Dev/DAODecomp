// Candidate for 0x0058C080 GraphicsStructures::ObjectNodeWeapontrailBlueprint::ObjectNodeWeapontrailBlueprint.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

class ObjectNodeWeapontrailBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeWeapontrailBlueprint();
    virtual ~ObjectNodeWeapontrailBlueprint();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
    int pad0[0x134 / 4];
    std::wstring name;
    std::wstring name2;
    bool flag170;
};

}

// FUNCTION: 0x0058C080
GraphicsStructures::ObjectNodeWeapontrailBlueprint::ObjectNodeWeapontrailBlueprint()
{
    flag170 = false;
}
