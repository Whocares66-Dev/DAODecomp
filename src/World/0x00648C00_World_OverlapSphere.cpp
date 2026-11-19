class Scene {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30(void* outHits, void* centre, float radius, unsigned int mask, int extra);
};

class World {
public:
    static Scene* CurrentScene();
    static void __stdcall OverlapSphere(void* outHits, void* centre, float radius, unsigned int mask);
};

// FUNCTION: 0x00648C00
void __stdcall World::OverlapSphere(void* outHits, void* centre, float radius, unsigned int mask)
{
    Scene* scene = CurrentScene();
    if (scene != 0) {
        scene->unk30(outHits, centre, radius, mask, 0);
    }
}
