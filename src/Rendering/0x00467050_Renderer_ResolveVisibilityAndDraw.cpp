namespace Umbra
{
class Camera
{
  public:
    void resolveVisibility(void *commander, int flags, float t);
};
} // namespace Umbra

class SpeedTree
{
  public:
    static void SetCameraAndLodFactor(void *camera);
};

class SceneObject
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void GetVisibleList(void *out);
};

class Renderer
{
  public:
    class ShadowMaps
    {
      public:
        static bool IsEnabled();
        static void UpdatePartitionCells(void *cells);
    };
    class EclipseUmbraScene
    {
      public:
        void ClearObjectsVisibleFlag();
        void UpdateUmbraCamera(void *camera);
    };

    int pad0[0x14 / 4];
    void *unk14;
    int unk18;
    void *unk1C;
    int unk20;
    void *unk24;
    void *unk28;
    int unk2C;
    int unk30[(0x4c - 0x30) / 4];
    unsigned char unk4C;
    unsigned char unk4D;

    void DrawVisibleOnDirectDriver();
    void ResolveVisibilityAndDraw(void *camera);
};

// FUNCTION: 0x00467050
void Renderer::ResolveVisibilityAndDraw(void *camera)
{
    if (unk4D != 1)
    {
        unk28 = camera;
        SpeedTree::SetCameraAndLodFactor(camera);
        ((SceneObject *)camera)->GetVisibleList(unk30);
        ((EclipseUmbraScene *)this)->ClearObjectsVisibleFlag();
        ((EclipseUmbraScene *)this)->UpdateUmbraCamera(camera);
        ((Umbra::Camera *)unk24)->resolveVisibility(unk14, 1, 0.0f);
        if (ShadowMaps::IsEnabled())
        {
            ShadowMaps::UpdatePartitionCells(unk1C);
        }
        ((Renderer *)unk14)->DrawVisibleOnDirectDriver();
    }
}
