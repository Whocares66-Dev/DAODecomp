class GNewOverrideBase
{
};
struct GRendererNode
{
    GRendererNode *unk0;
    GRendererNode *unk4;
    GRendererNode(GRendererNode *list)
    {
        unk4 = list->unk4;
        unk0 = list;
        list->unk4->unk0 = this;
        list->unk4 = this;
    }
};
class GTexture : public GNewOverrideBase
{
  public:
    GTexture(GRendererNode *list) : unk4(1), node(list)
    {
    }
    virtual ~GTexture();
    virtual bool InitDynamicTexture(int, int, int, int, int, int) = 0;
    virtual bool InitTexture(void *, int, int) = 0;
    virtual bool InitTextureFromFile(char *, int, int) = 0;
    virtual void Update(int, int, void *, void *) = 0;
    virtual void vf14() = 0;
    virtual void isValid() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    int unk4;
    GRendererNode node;
};
class GTextureImplNode : public GTexture
{
  public:
    GTextureImplNode(GRendererNode *list);
    virtual ~GTextureImplNode();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void *unk10;
    char unk14;
    void *unk18;
};
// FUNCTION: 0x00A276F0
GTextureImplNode::GTextureImplNode(GRendererNode *list) : GTexture(list), unk10(0), unk14(0), unk18(0)
{
}
