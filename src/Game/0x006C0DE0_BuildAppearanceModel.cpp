#include "ResourceHandle.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "ECBase/ECString.h"
namespace GraphicsStructures
{
class Morph
{
  public:
    bool Load(void *);
};
} // namespace GraphicsStructures
namespace std
{

template <class T> class vector
{
  public:
    int pad[4];
    vector(unsigned);
    ~vector();
    void push_back(const T &);
    void _Tidy();
};
} // namespace std
namespace Gff4
{
class BlockRef
{
  public:
    void *a;
    int b, c;
    unsigned GetListCount();
    unsigned char GetListElementByte(int);
    BlockRef *GetStructFieldRef(BlockRef *, unsigned);
};
} // namespace Gff4
class SaveGame
{
  public:
    Gff4::BlockRef GetPlayerCharCharStruct();
};
class CCCreature
{
  public:
    char pad[0x7d4];
    char charType;
};
class CClientExoApp
{
  public:
    char pad[0x14c];
    SaveGame *saveGame;
    CCCreature *GetCreatureById(unsigned);
};
extern CClientExoApp *g_clientExoApp;
namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    void *target;
    bool weak;
    SynchSafePointer(void *);
    ~SynchSafePointer()
    {
        Release();
    }
    void Release();
};
} // namespace Multithreading
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int pad[4];
    ECDynArray(unsigned);
    ~ECDynArray()
    {
        ((std::vector<T> *)this)->_Tidy();
    }
};
} // namespace ECBase
struct TintBlock;
class AnimBase
{
  public:
    void AddLodModelName(void *, unsigned);
    static bool LoadAppearanceModels(AnimBase *, void *, int, bool, void *);
};
class Core
{
  public:
    template <class T> T *VectorAtOrEmpty(unsigned);
};
class CAppearance
{
  public:
    char pad0[0x58];
    unsigned short appearanceType, originalAppearanceType;
    char pad1[0xcc];
    char unk128;
    char pad2[0xbb];
    ResourceHandle morphRef;
    void *GetHeadMorph(bool);
    unsigned GetModelKind(unsigned char);
    ECBase::ECString PartModelName(int, int, bool);
    void HeadModels(std::vector<ECBase::ECString> *, bool, char);
    bool BodyModels(std::vector<ECBase::ECString> *, ECBase::ECDynArray<TintBlock> *);
    static bool SetupHeadParts(CAppearance *, AnimBase *);
};
namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void *GetDriver();
    static D3DGraphicsDriverManager *Get();
};
} // namespace D3DDriver
// FUNCTION: 0x006C0DE0
bool BuildAppearanceModel(CAppearance *appearance, AnimBase *anim, bool mode, unsigned id)
{
    appearance->unk128 = 0;
    if (g_clientExoApp && g_clientExoApp->saveGame && g_clientExoApp->GetCreatureById(id) &&
        g_clientExoApp->GetCreatureById(id)->charType == 1 && !*(void **)appearance->GetHeadMorph(true))
    {
        unsigned short type = appearance->appearanceType;
        unsigned short original = appearance->originalAppearanceType;
        if (type == original)
        {
            Gff4::BlockRef list;
            SaveGame *save = g_clientExoApp->saveGame;
            Gff4::BlockRef root = save->GetPlayerCharCharStruct();
            if (root.a && (root.GetStructFieldRef(&list, 0x4236), list.a) && list.GetListCount() > 0)
            {
                unsigned count = list.GetListCount();
                char *data = (char *)::operator new(count);
                for (unsigned i = 0; i < count; ++i)
                    data[i] = list.GetListElementByte(i);
                struct
                {
                    void *data;
                    unsigned size;
                } input = {data, count};
                GraphicsStructures::MorphBuilderXML builder(D3DDriver::D3DGraphicsDriverManager::Get()->GetDriver());
                if (((GraphicsStructures::Morph *)&builder)->Load(&input))
                {
                    Multithreading::SynchSafePointer<int> p(builder.TakeMorph());
                    if (p.target)
                        appearance->morphRef = *(ResourceHandle *)&p;
                }
                ::operator delete(data);
            }
        }
    }
    std::vector<ECBase::ECString> names(0);
    ECBase::ECString name;
    switch (appearance->GetModelKind(0))
    {
    case 1:
    case 2:
        name = appearance->PartModelName(255, 0, true);
        if (!name.size())
            return false;
        names.push_back(name);
        if (!AnimBase::LoadAppearanceModels(anim, &names, id, mode, appearance))
            return false;
        break;
    case 4:
        appearance->HeadModels(&names, true, 1);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(1), 2);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(1), 3);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(5), 2);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(5), 3);
        name = appearance->PartModelName(255, 0, true);
        if (!name.size())
            return false;
        names.push_back(name);
        if (!AnimBase::LoadAppearanceModels(anim, &names, id, mode, appearance))
            return false;
        break;
    case 8:
        appearance->HeadModels(&names, true, 1);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(1), 2);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(1), 3);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(5), 2);
        anim->AddLodModelName(((Core *)&names)->VectorAtOrEmpty<ECBase::ECString>(5), 3);
        {
            ECBase::ECDynArray<TintBlock> tints(0);
            appearance->BodyModels(&names, &tints);
            if (!AnimBase::LoadAppearanceModels(anim, &names, id, mode, appearance))
                return false;
        }
        break;
    default:
        return false;
    }
    if (!mode)
        return CAppearance::SetupHeadParts(appearance, anim);
    return true;
}
