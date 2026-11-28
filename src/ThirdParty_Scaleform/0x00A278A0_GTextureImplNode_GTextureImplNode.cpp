class GNewOverrideBase
{
};
struct GRendererNode
{
    GRendererNode *unk0;
    GRendererNode *unk4;
};
class GTexture : public GNewOverrideBase
{
  public:
    virtual ~GTexture()
    {
    }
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
template <class T> class GArrayDataBase
{
  public:
    void Clear();
};
namespace GMemory
{
void __stdcall Free(void *);
}
class GTextureImplNode : public GTexture
{
  public:
    virtual ~GTextureImplNode();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void *unk10;
    char unk14;
    GArrayDataBase<void> *unk18;
};
// FUNCTION: 0x00A278A0
GTextureImplNode::~GTextureImplNode()
{
    GArrayDataBase<void> *p = unk18;
    if (p && unk14)
    {
        p->Clear();
        GMemory::Free(p);
    }
    if (node.unk4)
    {
        GRendererNode *prev = (GRendererNode *volatile &)node.unk0;
        prev->unk4 = (GRendererNode *volatile &)node.unk4;
        node.unk4->unk0 = node.unk0;
        node.unk0 = 0;
        node.unk4 = 0;
    }
}
