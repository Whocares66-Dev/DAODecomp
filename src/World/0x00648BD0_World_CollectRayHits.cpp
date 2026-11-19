class Scene {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void CollectHits(void* outHits, void* from, void* to, unsigned int mask, unsigned int zero, unsigned int flag);
};

class World {
public:
    static Scene* CurrentScene();
    static void __stdcall CollectRayHits(void* outHits, void* from, void* to, unsigned int mask, unsigned int flag);
};

// FUNCTION: 0x00648BD0
void __stdcall World::CollectRayHits(void* outHits, void* from, void* to, unsigned int mask, unsigned int flag)
{
    Scene* scene = CurrentScene();
    if (scene != 0) {
        scene->CollectHits(outHits, from, to, mask, 0, flag);
    }
}
