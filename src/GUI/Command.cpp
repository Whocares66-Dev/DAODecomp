// The original translation unit of the object 0x007B1650..0x007B1730 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIPaperdoll.h"
#include "CCCreature.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "CAppearance.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "Graphics/IBaseObject.h"
#include "LodManager.h"
#include "PortraitSettings.h"
#include "ScriptVariableTable.h"
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"
#include <windows.h>

extern LodManager g_lodManager;

extern CClientExoApp *g_clientExoApp;

extern int g_paperCreatureTag;

namespace GraphicsStructures
{
class Object;

}

namespace GUI
{
void CopyEquipmentToPaperCreature(GraphicsStructures::Object *, GraphicsStructures::Object *, CCCreature *);

}

using GUI::GUIPaperdoll;

typedef GUI::GUIPaperdoll::CommandCreateCreature CommandCreateCreature;

__forceinline Graphics::IBaseObject *PaperdollModel(CCObject *c)
{
    void *p = c->CCObject::GetCurrentModel();
    return (Graphics::IBaseObject *)((p ? (char *)p - 8 : 0) + 8);
}

__forceinline void SetPlaceXYZVal(Graphics::IBaseObject *m, const Math::Vector4f &pos)
{
    m->SetPlaceXYZ(&pos.x);
}

#include "GUI/ComposeMorphTask.h"
#include "ECResMan/ReadRequest.h"
#include "GraphicsStructures/Object.h"
#include "Multithreading/ThreadManager.h"
// Asks Math/VectorUA4f.h and GUI/HeadPreset.h for the constructors that leave a vector unwritten.
#include "GraphicsStructures/GraphicsStructuresManager.h"
#pragma warning(disable : 4716)
#include "AnimBaseWield.h"
#include "CameraRig.h"
#include "CCArea.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CCWayPoint.h"
#include "CRules.h"
#include "CharGenAssignAbilityMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ResMan.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "EquipmentChangedMessage.h"
#include "Gff4/BlockRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/RenderTarget.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/SceneCamera.h"
#include "GUI/CharGenMorphConfig.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICharGen.h"
#include "GUI/GUIScene.h"
#include "GUI/IPaperdollLister.h"
#include "GUI/MorphMatParamList.h"
#include "GUI/MorphMatVecParamList.h"
#include "GUI/MorphTextureParamList.h"
#include "GuiMovie.h"
#include "IGUISystem.h"
#include "LoadSeededCharactersMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
#include "PortraitProperties.h"
#include "PortraitRenderer.h"
#include "Renderer/ClearColor.h"
#include "Renderer/ShaderParameter.h"
#include "Renderer/Renderer.h"
#include "Resources.h"
#include "RotatePaperdollCameraMessage.h"
#include "RotatePaperdollLeftMessage.h"
#include "RotatePaperdollRightMessage.h"
#include "SaveGame.h"
#include "SetCameraPresetMessage.h"
#include "SharedCharacterStage.h"
#include "SmartData/TokenManager.h"
#include "TexManager/TextureManager.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "UpdatePortraitMessage.h"
#include "VfxManager.h"
#include "WideStringStream.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"

extern "C" void _ReadBarrier();

#pragma intrinsic(_ReadBarrier)

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;

extern Eclipse::IGraphicsInternal *g_graphics;

extern int g_paperCreatureTag;

extern ECBase::ECDynArray<CCCreature *> g_paperdollCreatures;

extern Map<unsigned int, Multithreading::SynchSafePointer<GraphicsStructures::Morph> > g_paperdollHeadMorphByCreature;

extern unsigned int DAT_00AF046C;

namespace Graphics
{
GraphicsDriver *__cdecl GetDirectDriver();

}

namespace CharGen
{
void __cdecl ReleaseRims();

}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

template <> void std::vector<unsigned int>::push_back(const unsigned int &value);

template <> void std::vector<GUI::GUIPaperdoll::Command *>::push_back(GUI::GUIPaperdoll::Command *const &value);

template <> void std::vector<GUI::HeadPreset::ModelWeight>::push_back(const GUI::HeadPreset::ModelWeight &value);

template <> void std::vector<GUI::HeadPreset::MaterialValue>::push_back(const GUI::HeadPreset::MaterialValue &value);

template <> void std::vector<GUI::HeadPreset::MaterialVector>::push_back(const GUI::HeadPreset::MaterialVector &value);

template <> void std::vector<GUI::HeadPreset::Texture>::push_back(const GUI::HeadPreset::Texture &value);

template <> void std::vector<GUI::GUIPaperdoll::TattooEntry>::push_back(const GUI::GUIPaperdoll::TattooEntry &value);

template <> void std::vector<GUI::GUIPaperdoll::TattooEntry>::resize(unsigned int n);

template <> void std::vector<ECBase::ECString>::resize(unsigned int n);

template <> std::vector<ECBase::ECString>::~vector();

template __declspec(noinline) void std::vector<GUI::GUIPaperdoll::Command *>::_Tidy();

template <> void std::vector<unsigned int>::_Tidy() throw();

template <> void std::vector<GUI::HeadPreset::ModelWeight>::_Tidy();

template <> void std::vector<GUI::GUIPaperdoll::TattooEntry>::_Tidy();

template <>
ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray(const ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> &);

template <> void *ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At(unsigned int n);

template <>
__declspec(noalias) Multithreading::SynchSafePointer<GraphicsStructures::Morph> &Map<
    unsigned int, Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::FindValue(const unsigned int &);

// Helper for RegisterHandler_* message handler construction.
template <class Msg, bool (GUI::GUIPaperdoll::*Handler)(const Msg &), class MemberFn, MemberFn Callback>
static __forceinline Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, Msg, Handler> *
AllocPaperdollHandler()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, Msg, Handler> HandlerType;
    HandlerType *h = static_cast<HandlerType *>(::operator new(sizeof(HandlerType)));
    if (h)
    {
        h->HandlerType::MemberFunctionMessageHandler();
        *reinterpret_cast<MemberFn *>(&h->handlerFn) = Callback;
        return h;
    }
    return 0;
}

static __forceinline Multithreading::SynchSafePointer<int> CreateRenderTargetHelper(
    const ECBase::ECString &name, int width, int height, int mipLevels, int format, unsigned char flagB,
    unsigned char flagA, unsigned char flagC)
{
    return TexManager::TextureManager::Get()->CreateRenderTarget((void *)&name, width, height, mipLevels, format, flagB,
                                                                 flagA, flagC);
}

struct ClearColorInit : Renderer::ClearColor
{
    __forceinline ClearColorInit(float r_, float g_, float b_, float a_)
    {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
};

static __forceinline const wchar_t *FindAliasCStr(const ECBase::ECString &key)
{
    return ECFileAccess::Aliases::Get()->Find(key).c_str();
}

static __forceinline GUI::GUIPaperdoll::Command *&CommandAt0(ECBase::ECDynArray<GUI::GUIPaperdoll::Command *> &cmds)
{
    if (cmds.RawFirst() == 0 || cmds.InlineSize() == 0)
        return ECBase::ECDynArray<GUI::GUIPaperdoll::Command *>::s_default;
    if (!(cmds.InlineSize() > 0))
        _invalid_parameter_noinfo();
    return *cmds.RawFirst();
}

// The token object of that name is cleared: the name is the caller's temporary.
static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

// The morph material's part and parameter names are the caller's temporaries
// (the parameter is built first).
static __forceinline void SetEyebrowWeight(GUI::GUIPaperdoll *doll, const ECBase::ECString &part,
                                           const ECBase::ECString &parameter, float value)
{
    doll->SetMorphMaterialFloat(part, parameter, (unsigned)doll->eyebrows, value);
}

static __forceinline void CopyQuat(Quaternion *d, const Quaternion *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

// ReadWStringById constructs its output in caller-provided storage.
struct ReadTextStorage
{
    char storage[sizeof(ECBase::ECString)];
    __forceinline ReadTextStorage(Gff4::StructReader *reader, unsigned id, const ECBase::ECString &def)
    {
        reader->ReadWStringById(this, id, (void *)&def);
    }
    __forceinline ~ReadTextStorage()
    {
        ((ECBase::ECString *)this)->~ECString();
    }
};

static __forceinline int RandMod(int n)
{
    return rand() % n;
}

static __forceinline unsigned int RandModU(unsigned int n)
{
    return (unsigned int)rand() % n;
}

static __forceinline Renderer::ClearColor MakeClearColor(float r, float g, float b, float a)
{
    Renderer::ClearColor c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

static __forceinline const ECBase::ECString *CameraNamePtr(const ECBase::ECString &name)
{
    return &name;
}

static __forceinline void SetRendererFlag7C(Renderer::Renderer *r, bool enabled)
{
    r->flag7C = enabled;
}

static __forceinline void SetSceneRenderer(Graphics::ISceneInstance *s, Renderer::Renderer *r)
{
    s->offscreenTarget = r;
}

static __forceinline const wchar_t *FolderCStr(const CClientExoApp *app)
{
    const SaveGame &sg = *app->saveGame;
    return sg.characterFolderName.c_str();
}

static __forceinline void SetPaperdollSceneFlag8C(GUI::GUIPaperdoll *p, bool b)
{
    Graphics::ISceneInstance *s = p->p84;
    s->unk8C = b;
}

static __forceinline CAppearance *GetCreatureAppearance(CCCreature *c)
{
    return c->appearance;
}

static __forceinline SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *GetCreatureStats(
    CCCreature *c)
{
    return &c->stats;
}

static __forceinline CCCreature *&PaperdollCreatureAt(unsigned int i)
{
    if (i < g_paperdollCreatures.size())
        return g_paperdollCreatures.ElementAt(i);
    return ECBase::ECDynArray<CCCreature *>::s_default;
}

template <> CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);

// Explicit construction keeps the temporary's address independent of the
// constructor return value.
class ScopedPathString
{
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];

  public:
    __forceinline ScopedPathString(const wchar_t *path)
    {
        get().ECString::ECString(path);
    }
    __forceinline ~ScopedPathString()
    {
        get().~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }
};

template <class T> static __forceinline void RegisterTokenObject(const ECBase::ECString &name, T *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned hash = Crc32Wide((void *)name.c_str(), (int)name.size());
    tm->SetObject(hash, object);
    tm->tokens.SetMemberName((void *)&name, hash);
}

template <class A> static __forceinline void RegisterNamedMember(A *attr, const ECBase::ECString &name, void *member)
{
    unsigned hash = Crc32Wide((void *)name.c_str(), (int)name.size());
    attr->AddMember(hash, member);
    attr->SetMemberName((void *)&name, hash);
}

template <class T> static __forceinline void RegisterMessageText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

typedef ECBase::ECList<ECFileAccess::DirectoryEntry> DirectoryList;

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false)
{
}

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

template <> inline __declspec(noinline) ECFileAccess::DirectoryEntry *DirectoryList::front(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &unkC;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> inline __declspec(noinline) ECFileAccess::DirectoryEntry *DirectoryList::GetNext(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        cursor->second = (cursor->first != end());
    }
    return cursor->second ? &*cursor->first : &unkC;
}

template <> std::list<ECFileAccess::DirectoryEntry>::size_type std::list<ECFileAccess::DirectoryEntry>::size() const;

template <> void std::vector<GUI::GUIPaperdoll::CharData *>::push_back(GUI::GUIPaperdoll::CharData *const &);

namespace ECFileAccess
{
bool FindFiles(const ECBase::ECString &directory, const ECBase::ECString &pattern, DirectoryList &files, bool sort);

}

static __forceinline void AddSeededSource(const ECBase::ECString &name)
{
    ECResMan::Manager()->AddSource(&name, false, 40000, 0, 0, 1, 0);
}

typedef GUI::GUIPaperdoll::CharData SeededCharacter;

static __forceinline void AppendCharacter(ECBase::ECDynArray<SeededCharacter *> &characters, SeededCharacter *character)
{
    characters.push_back(character);
}

// FUNCTION: 0x007B1650 GUI::GUIPaperdoll::Command::~Command
void ForceCommandDestructor(GUI::GUIPaperdoll::Command *c)
{
    c->GUI::GUIPaperdoll::Command::~Command();
}

// From src/GUI/0x007B1680_GUI_GUIPaperdoll_CommandCreateCreature_Finish.cpp
// FUNCTION: 0x007B1680
void GUI::GUIPaperdoll::CommandCreateCreature::Finish()
{
    if (busy)
    {
        AnimBase *a = pendingCreature->GetAnimation();
        if (a->HasAnyLodSlot())
        {
            do
            {
                Sleep(10);
                g_lodManager.Update(0.0f);
                a = pendingCreature->GetAnimation();
            } while (a->HasAnyLodSlot());
        }
        Execute();
        busy = false;
    }
}

// FUNCTION: 0x007B16F0
void GUI::GUIPaperdoll::CommandCreateMorph::Finish()
{
    if (busy != 0)
    {
        owner->done.Wait(0xffffffff);
        Execute();
        busy = 0;
    }
}

// FUNCTION: 0x007B1720
void GUI::GUIPaperdoll::RefreshTokens()
{
    tokenObserver.Refresh();
}

static __forceinline Math::Vector4f &CopyCameraVector(Math::Vector4f &to, const Math::Vector4f &from)
{
    to.v = from.v;
    return to;
}

static __forceinline bool HasCreatureTag(ECBase::ECString &tag, const wchar_t *name)
{
    return tag == name;
}

static __forceinline float BoundsExtent(const Math::Vector4f &from, const Math::Vector4f &to,
                                        Math::Vector4f &difference, Vector3 &xyz)
{
    return Vector3::Magnitude(
        *static_cast<Vector3 *>(xyz.FromHomogeneous(Math::Vector4f::SubHomogeneous(&difference, &from, &to))));
}

static __forceinline void ScaleCameraAxis(Math::Vector4f *__restrict out, const Vector3 *__restrict axis,
                                          const float scale)
{
    out->x = scale * axis->x;
    out->y = scale * axis->y;
    out->z = scale * axis->z;
}

// inline, not forced: the original stores the height to the stack and reloads it
// before the multiply, and the SubHomogeneous argument registers follow from that
static inline float AppearanceHeight(const CAppearance *appearance)
{
    return appearance->height;
}

static __forceinline void CopyXYZ(Math::Vector4f &dest, const Math::Vector4f &src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

static __forceinline void CopyMorphSettings(GUI::GUIPaperdoll &dest, const GUI::GUIPaperdoll &source)
{
    // The executable copies all 50 morph settings in one block.
    const size_t begin = offsetof(GUI::GUIPaperdoll, mouthHeight);
    const size_t end = offsetof(GUI::GUIPaperdoll, tattoos);
    memcpy(reinterpret_cast<char *>(&dest) + begin, reinterpret_cast<const char *>(&source) + begin, end - begin);
}

static __forceinline unsigned VolatileWeightSize(GUI::HeadPreset *h)
{
    GUI::HeadPreset::ModelWeight *volatile *fp = &h->weights.RawFirstRef();
    GUI::HeadPreset::ModelWeight *volatile *lp = &h->weights.RawLastRef();
    GUI::HeadPreset::ModelWeight *f = *fp;
    return f == 0 ? 0 : (unsigned)(*lp - f);
}

static __forceinline GUI::HeadPreset::ModelWeight *VolatileWeightAt(GUI::HeadPreset *h, unsigned i)
{
    if (i < VolatileWeightSize(h))
    {
        GUI::HeadPreset::ModelWeight *volatile *fp = &h->weights.RawFirstRef();
        return *fp + i;
    }
    return &ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::s_default;
}

static __forceinline unsigned PushBackTexIndex(ECBase::ECDynArray<GUI::HeadPreset::Texture> &v,
                                               const GUI::HeadPreset::Texture &val)
{
    unsigned n = v.InlineSize();
    v.push_back(val);
    return n;
}

static __forceinline void AddPaperdollCommand(GUI::GUIPaperdoll *pd, GUI::GUIPaperdoll::Command *c)
{
    pd->commands.push_back(c);
}

static __forceinline AnimBase *GetCreatureAnimBarrier(CCCreature *creature)
{
    _ReadWriteBarrier();
    return creature->GetAnimation();
}

static __forceinline unsigned CmdSizeBarrier(const ECBase::ECDynArray<GUI::GUIPaperdoll::Command *> &a)
{
    struct Range
    {
        GUI::GUIPaperdoll::Command *const *first;
        GUI::GUIPaperdoll::Command *const *last;
    };
    const Range &range = *reinterpret_cast<const Range *>(
        &const_cast<ECBase::ECDynArray<GUI::GUIPaperdoll::Command *> &>(a).RawFirstRef());
    unsigned count = 0;
    GUI::GUIPaperdoll::Command *const *begin = range.first;
    if (begin)
    {
        GUI::GUIPaperdoll::Command *const *end = range.last;
        count = unsigned(end - begin);
    }
    return count;
}

static __forceinline GUI::GUIPaperdoll::Command **CmdAtBarrier(ECBase::ECDynArray<GUI::GUIPaperdoll::Command *> &a,
                                                               unsigned i)
{
    if (i < a.InlineSize())
    {
        GUI::GUIPaperdoll::Command **slot = &a.CheckedAt(i);
        _ReadWriteBarrier();
        return slot;
    }
    return &ECBase::ECDynArray<GUI::GUIPaperdoll::Command *>::s_default;
}

static __forceinline void SetTattooOpacity(GUI::GUIPaperdoll *doll, const ECBase::ECString &part,
                                           const ECBase::ECString &parameter, int component)
{
    doll->SetMorphMaterialFloat(part, parameter, component, doll->tattooIntensity);
}

// The configuration's tattoo names, read through the const vector: size() and
// the checked const operator[] (BuildTattooList 0x00804390).
static __forceinline unsigned ConfigTattooCount(const GUI::CharGenMorphConfig *cfg)
{
    return cfg->tattoos.size();
}

static __forceinline const ECBase::ECString &ConfigTattooAt(const GUI::CharGenMorphConfig *cfg, unsigned i)
{
    return cfg->tattoos[i];
}

static __forceinline ECBase::ECString &DynStrAtVolatile(ECBase::ECDynArray<ECBase::ECString> &arr, unsigned idx)
{
    if (arr.RawFirst() != 0 && idx < arr.InlineSize())
    {
        ECBase::ECString *volatile *p = &arr.RawFirstRef();
        return (*p)[idx];
    }
    return ECBase::ECDynArray<ECBase::ECString>::s_default;
}

static __forceinline const unsigned int &HairComponent(GUI::GUIPaperdoll *doll, unsigned int index)
{
    int race = doll->GetHeroRaceGenderIndex();
    GUI::CharGenMorphConfig *__restrict config = GUI::CharGenMorphConfig::Get();
    return config->listD0[race][index];
}

static __forceinline void ApplyHairWeight(GUI::GUIPaperdoll *doll, unsigned int index, float value,
                                          const ECBase::ECString &part, const ECBase::ECString &parameter)
{
    doll->SetMorphMaterialFloat(part, parameter, HairComponent(doll, index) + 3, value);
}

static __forceinline unsigned int FloatToUInt(float f)
{
    return (unsigned int)f;
}

static __forceinline wchar_t &SkinCharacter(ECBase::ECString &s, unsigned i)
{
    if (i <= s.size())
        return s[i];
    return s[s.size()];
}

class SkinString : public ECBase::ECString
{
  public:
    __forceinline SkinString(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

static __forceinline void SetLipTint(GUI::GUIPaperdoll *doll, const ECBase::ECString &part,
                                     const ECBase::ECString &parameter)
{
    doll->SetMorphMaterialFloat(part, parameter, 0, doll->lipIntensity);
}

static __forceinline ECBase::ECDynArray<ECBase::ECString> &GetHairModels(GUI::CharGenMorphConfig *config, int index)
{
    return config->list70[index];
}

static __forceinline ECBase::ECDynArray<unsigned int> &GetHairSubIndices(GUI::CharGenMorphConfig *config, int index)
{
    return config->listD0[index];
}

static __forceinline ECBase::ECDynArray<ECBase::ECString> &GetBeards(GUI::CharGenMorphConfig *config, int index)
{
    return config->beards[index];
}

static __forceinline void CopyTargetWeight(GUI::GUIPaperdoll *doll, const ECBase::ECString &target,
                                           const ECBase::ECString &name)
{
    doll->SetMorphTargetWeight(target, doll->GetMorphTargetWeight(name), true);
}

#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"

// The field stores its list offset relative to the image data.
__forceinline Gff4::ListReader Gff4::StructReader::ReadList(void *valueRef)
{
    const Gff4::Field *field = static_cast<const Gff4::Field *>(valueRef);
    if (field)
    {
        int fieldOffset = field->unk08;
        int listOffset = *reinterpret_cast<const int *>(fieldOffset + dataPtr);
        if (listOffset != -1)
        {
            unsigned elementType = static_cast<unsigned short>(field->typeWord);
            unsigned imageAddress = reinterpret_cast<unsigned>(this->image);
            unsigned data = image->dataBase + imageAddress;
            unsigned address = data + listOffset;
            return Gff4::ListReader(address, imageAddress, imageSize, elementType);
        }
    }
    return Gff4::ListReader(0, 0, 0, -1);
}

static __forceinline unsigned int StringCount(const Gff4::StructReader::ListPointer &list, bool valid)
{
    return valid ? *reinterpret_cast<const unsigned int *>(list.data + list.offset) : 0;
}

static __forceinline unsigned int StructCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0;
}

static __forceinline float ReadFloatField(Gff4::StructReader &reader, unsigned int id, float defaultValue)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, &defaultValue);
}

static __forceinline float ReadFloatField(Gff4::StructReader &reader, unsigned int id, float *defaultValue)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, defaultValue);
}

static __forceinline unsigned int ReadDwordField(Gff4::StructReader &reader, unsigned int id, unsigned int defaultValue)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadDword(field, &defaultValue);
}

static __forceinline unsigned ColorCount(ECBase::ECDynArray<ECBase::ECString> GUI::CharGenMorphConfig::*colors)
{
    const GUI::CharGenMorphConfig *config = GUI::CharGenMorphConfig::Get();
    return (config->*colors).size();
}

template <> void std::vector<GUI::HeadPreset::MaterialVector>::push_back(const GUI::HeadPreset::MaterialVector &);

static __forceinline unsigned AppendMaterialVector(ECBase::ECDynArray<GUI::HeadPreset::MaterialVector> &materials,
                                                   const GUI::HeadPreset::MaterialVector &entry)
{
    const unsigned count = materials.InlineSize();
    materials.push_back(entry);
    return count;
}

inline Resources::~Resources()
{
    Release();
}

template <class E, template <class> class L, template <class> class S, class N>
inline __declspec(noinline) ECBase::ECDynArray<E> *SmartData::Attribute<ECBase::ECDynArray<E>, L, S,
                                                                        N>::GetValueAddress()
{
    return &this->value;
}

namespace
{
__forceinline Gff4::Field *FindField(Gff4::StructReader &reader, unsigned int id)
{
    Gff4::TemplateView view;
    return reader.GetTemplateView(&view)->FindFieldById(id);
}

__forceinline unsigned int ReadDwordById(Gff4::StructReader &reader, unsigned int id, const unsigned int &fallback)
{
    Gff4::Field *field = FindField(reader, id);
    return reader.ReadDword(field, const_cast<unsigned int *>(&fallback));
}

__forceinline unsigned char ReadByteById(Gff4::StructReader &reader, unsigned int id, const unsigned char &fallback)
{
    Gff4::Field *field = FindField(reader, id);
    return reader.ReadByte(field, const_cast<unsigned char *>(&fallback));
}

__forceinline Gff4::ListReader ReadListById(Gff4::StructReader &reader, unsigned id)
{
    Gff4::Field *field = FindField(reader, id);
    if (field)
    {
        int fieldOffset = field->unk08;
        int offset = *reinterpret_cast<const int *>(reader.dataPtr + fieldOffset);
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::ImageHeader *image = reader.image;
            unsigned size = reader.imageSize;
            unsigned base = reinterpret_cast<unsigned>(image);
            unsigned address = base + image->dataBase + offset;
            return Gff4::ListReader(address, base, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

template <class T> T ReadValueAt(void *data, unsigned int offset);

template <> __forceinline int ReadValueAt<int>(void *data, unsigned int offset)
{
    return static_cast<int>(Gff4::ReadDwordAt(data, offset));
}

template <> __forceinline float ReadValueAt<float>(void *data, unsigned int offset)
{
    return Gff4::ReadFloat(data, offset);
}

// Adds each value of a list of scalars to the attribute's array, once.
template <class T, class A> __forceinline void ReadUniqueValues(Gff4::StructReader &reader, unsigned int id, A &attr)
{
    Gff4::StructReader::ListPointer list;
    reader.MakeListReader(&list, FindField(reader, id));
    if (reader.dataPtr != 0)
    {
        const char *data = list.data;
        unsigned int offset = list.offset;
        unsigned int count = data && offset != ~0u ? *reinterpret_cast<const unsigned int *>(data + offset) : 0;
        ECBase::ECDynArray<SmartData::Attribute<T> > *values = attr.GetValueAddress();
        for (unsigned i = 0; i < count; ++i)
        {
            SmartData::Attribute<T> value(ReadValueAt<T>(list.data, offset + (i + 1) * sizeof(T)));
            if (values->IndexOf(value) != -1)
                continue;
            values->push_back(value);
        }
        attr.NotifyObservers();
    }
}

} // namespace

#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatListRef.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include <stdio.h>

using ECBase::ECDynArray;

using ECBase::ECString;

using Gff4::FlatFile;

using Gff4::FlatRef;

namespace GUI
{
void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

}

template <> void std::vector<Gff4::Field>::_Tidy() throw();

template <> void std::vector<float>::_Tidy() throw();

// Keeping the matched FlatFile/FlatRef inline-header bodies visible lets VC8
// prove stack-local string/scalar pointers passed by address do not escape.
inline __declspec(noinline) int Gff4::FlatFile::AddString(void *name)
{
    wchar_t *s = *static_cast<wchar_t **>(name);
    if (s == 0 || *s == L'\0')
    {
        return -1;
    }
    ECBase::ECString key(s);
    unsigned int result;
    if (strings.Contains(key))
    {
        unsigned int *v = &strings.GetOrDefault(key);
        return *v;
    }
    short *data = *static_cast<short **>(name);
    unsigned int r = AppendData(2, 2, data, true, wcslen(reinterpret_cast<wchar_t *>(data)) + 1);
    unsigned int value = r;
    refs.insert(RefMap::value_type(r, 0xE));
    strings.Insert(key, value);
    result = r;
    return result;
}

inline __declspec(noinline) void Gff4::FlatRef::SetDwordField(void *field, const unsigned int *v)
{
    if (field)
    {
        unsigned int *p = static_cast<unsigned int *>(GetFieldPtr(field));
        *p = *v;
    }
}

inline __declspec(noinline) void Gff4::FlatRef::SetByteField(void *fieldRef, const unsigned char *value)
{
    if (fieldRef != 0)
    {
        unsigned char *p = static_cast<unsigned char *>(GetFieldPtr(fieldRef));
        *p = *value;
    }
}

static __forceinline void Add(Gff4::Template &record, unsigned id, const unsigned &type)
{
    record.AddField(id, Gff4::FieldType(type));
}

static __forceinline void SetString(FlatRef &ref, unsigned id, const ECString &text)
{
    ref.SetStringField(id, const_cast<ECString *>(&text));
}

static __forceinline Gff4::Field *FindField(FlatRef &ref, unsigned id)
{
    return ref.GetTemplateView().FindFieldById(id);
}

static __forceinline void WriteString(FlatRef &ref, unsigned id, const ECString &text)
{
    Gff4::Field *field = FindField(ref, id);
    const wchar_t *chars = text.c_str();
    if (field)
        ref.SetOffsetField(field, ref.file->AddString(&chars));
}

static __forceinline void SetOffset(FlatRef &ref, unsigned id, unsigned offset)
{
    ref.SetOffsetField(FindField(ref, id), offset);
}

static __forceinline void SetDword(FlatRef &ref, unsigned id, const unsigned &value)
{
    ref.SetDwordField(FindField(ref, id), &value);
}

static __forceinline void SetFloat(FlatRef &ref, unsigned id, const float &value)
{
    ref.SetFloatField(FindField(ref, id), &value);
}

static __forceinline void ListElement(FlatFile &file, unsigned offset, unsigned index, FlatRef &storage, FlatRef &out)
{
    FlatRef *list = static_cast<FlatRef *>(file.GetOffsetFirstRefAt(&storage, offset));
    Gff4::TemplateView view;
    unsigned stride = list->file->GetTemplateView(&view, list->field8)->GetStructSize();
    out.Set(list->file, list->field8, list->offset + 4 + stride * index);
}

static __forceinline void SetVector(FlatRef &ref, unsigned id, const Math::VectorUA4f *source)
{
    Math::Vector4f value;
    if (!source)
        memset(&value, 0, sizeof(value));
    else
        memcpy(&value, source, sizeof(value));
    ref.SetVector4Field(reinterpret_cast<Gff4::FieldRef *>(FindField(ref, id)), &value.x);
}

typedef Map<unsigned, int> AbilityMap;

static __forceinline AbilityMap::Iterator BeginAttributes(const AbilityMap &map)
{
    AbilityMap::Iterator first((AbilityMap::Iterator::UninitTag()));
    if (map.entries.size() == 0)
        first.valid = false;
    else
    {
        first.it = const_cast<AbilityMap::Tree &>(map.entries).begin();
        first.valid = true;
    }
    return first;
}

static __forceinline bool TryGetAttributeElement(FlatFile &file, unsigned offset,
                                                 const std::map<unsigned, int> &entries, unsigned index,
                                                 FlatRef &element)
{
    if (index >= entries.size())
        return false;
    Gff4::FlatListRef listStorage;
    Gff4::TemplateView strideView;
    static_cast<Gff4::FlatListRef *>(file.GetOffsetFirstRefAt(static_cast<void *>(&listStorage), offset))
        ->GetElement(element, index, strideView);
    return true;
}
