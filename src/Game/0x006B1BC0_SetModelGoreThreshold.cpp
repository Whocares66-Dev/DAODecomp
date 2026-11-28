namespace Graphics
{
class IRenderableNode;
}
namespace PtrVector_AtOrDefault
{
extern Graphics::IRenderableNode *s_default;
}
// Candidate for 0x006B1BC0 SetModelGoreThreshold.

namespace std
{
template <class T> class vector
{
  public:
    int allocator;
    T *first;
    T *last;
    T *storage_end;
    vector(unsigned n);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    __forceinline unsigned size() const
    {
        if (first == 0)
            return 0;
        return (unsigned)(last - first);
    }
    __forceinline T *at(unsigned i)
    {
        if (i < size())
            return first + i;
        return (T *)&PtrVector_AtOrDefault::s_default;
    }
};
class wstring
{
  public:
    int pad[7];
    wstring(const wchar_t *s);
    ~wstring();
};
} // namespace std

namespace Graphics
{
class MaterialObjectInstance;
class IRenderableNode
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual MaterialObjectInstance *GetMaterialInstance();
};
class MaterialObjectInstance
{
  public:
    void SetFloatParameter(std::wstring *name, float *value, bool flag);
};
} // namespace Graphics

namespace Graphics
{
class IBaseObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void GetNodesOfKind(int mode, std::vector<Graphics::IRenderableNode *> *out);
};
} // namespace Graphics

class AnimModelLods
{
  public:
    int unk0;
    Graphics::IBaseObject *unk4;
};
class AnimBaseWield
{
  public:
    int pad0[4];
    unsigned char flags;
    char pad11[7];
    AnimModelLods *modelLods;
    Graphics::IBaseObject *GetWeapon(int slot);
};

// FUNCTION:0x006B1BC0
bool __cdecl SetModelGoreThreshold(AnimBaseWield *model, float goreLevel)
{
    int count = 0;
    if (model != 0)
    {
        Graphics::IBaseObject *modelObject = model->modelLods->unk4;
        if (modelObject != 0)
        {
            std::vector<Graphics::IRenderableNode *> renderNodes(0);
            modelObject->GetNodesOfKind(1, &renderNodes);
            {
                count = (int)renderNodes.size();
                unsigned i = 0;
                if (0 < count)
                {
                    do
                    {
                        Graphics::IRenderableNode **p = renderNodes.at(i);
                        Graphics::MaterialObjectInstance *obj = (*p)->GetMaterialInstance();
                        if (obj != 0)
                        {
                            std::wstring name(L"mml_fGoreThreshold");
                            obj->SetFloatParameter(&name, &goreLevel, false);
                        }
                        i = i + 1;
                    } while ((int)i < count);
                }
            }
        }
        if ((model->flags & 4) != 0)
        {
            Graphics::IBaseObject *secondaryObject = model->modelLods->unk4;
            if (secondaryObject != 0)
            {
                std::vector<Graphics::IRenderableNode *> additionalRenderNodes(0);
                secondaryObject->GetNodesOfKind(1, &additionalRenderNodes);
                {
                    count = (int)additionalRenderNodes.size();
                    unsigned i = 0;
                    if (0 < count)
                    {
                        do
                        {
                            Graphics::IRenderableNode **p = additionalRenderNodes.at(i);
                            Graphics::MaterialObjectInstance *obj = (*p)->GetMaterialInstance();
                            if (obj != 0)
                            {
                                std::wstring name(L"mml_fGoreThreshold");
                                obj->SetFloatParameter(&name, &goreLevel, false);
                            }
                            i = i + 1;
                        } while ((int)i < count);
                    }
                }
            }
        }
        if ((model->flags & 2) != 0)
        {
            int slot = 3;
            int remainingSlots = 2;
            do
            {
                Graphics::IBaseObject *w = model->GetWeapon(slot);
                if (w != 0)
                {
                    std::vector<Graphics::IRenderableNode *> weaponNodes(0);
                    w->GetNodesOfKind(1, &weaponNodes);
                    {
                        count = (int)weaponNodes.size();
                        unsigned i = 0;
                        if (0 < count)
                        {
                            do
                            {
                                Graphics::IRenderableNode **p = weaponNodes.at(i);
                                Graphics::MaterialObjectInstance *obj = (*p)->GetMaterialInstance();
                                if (obj != 0)
                                {
                                    std::wstring name(L"mml_fGoreThreshold");
                                    obj->SetFloatParameter(&name, &goreLevel, false);
                                }
                                i = i + 1;
                            } while ((int)i < count);
                        }
                    }
                }
                slot = slot + 1;
                remainingSlots = remainingSlots - 1;
            } while (remainingSlots != 0);
        }
    }
    return true;
}
