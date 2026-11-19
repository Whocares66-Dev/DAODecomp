namespace Graphics {

class MaterialInstance;

class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    MaterialInstance* CreateInstance(void* materialName);
};

}

namespace Physics {

class ClothHandle {
public:
    virtual void Slot0(int flags);
};

}

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    bool CreateMaterialInstance(void* materialName);
private:
    int pad0[0x150 / 4];
    Physics::ClothHandle* clothHandle;
};

}

// FUNCTION: 0x00563740
bool GraphicsStructures::ObjectNodeCloth::CreateMaterialInstance(void* materialName)
{
    if (clothHandle != 0) {
        clothHandle->Slot0(1);
    }
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    Graphics::MaterialInstance* inst = mgr->CreateInstance(materialName);
    clothHandle = reinterpret_cast<Physics::ClothHandle*>(inst);
    if (inst != 0) return true;
    return false;
}
