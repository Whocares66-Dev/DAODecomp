// Asks Math/VectorUA4f.h and GUI/HeadPreset.h for the constructors that leave a vector unwritten.
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Graphics/GraphicsDriver.h"
#include "GUI/GUIPaperdoll.h"
#pragma warning(disable : 4716)
#include "AnimBase.h"
#include "AnimBaseWield.h"
#include "AnimModelLods.h"
#include "CameraRig.h"
#include "CAppearance.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CCWayPoint.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "CharGenAssignAbilityMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ResMan.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "EquipmentChangedMessage.h"
#include "GameModeController.h"
#include "Gff4/BlockRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/RenderTarget.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/SceneCamera.h"
#include "GUI/CharGenMorphConfig.h"
#include "GUI/ComposeMorphTask.h"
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
#include "LodManager.h"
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

Messages::ClassInfo GUI::GUIPaperdoll::s_classInfo = {-1, 0};

extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern CClientExoApp *g_clientExoApp;
extern CRules *g_rules;
extern Eclipse::IGraphicsInternal *g_graphics;
extern LodManager g_lodManager;
extern int g_paperCreatureTag;
ECBase::ECDynArray<CCCreature *> g_paperdollCreatures(0);
extern Map<unsigned int, Multithreading::SynchSafePointer<GraphicsStructures::Morph> > g_paperdollHeadMorphByCreature;
extern const unsigned int DAT_00AF046C;

namespace CharGen
{
void __cdecl ReleaseRims();
void __cdecl PreloadRims();
void __cdecl WaitForRims();
} // namespace CharGen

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

// FUNCTION: 0x007B21B0
void GUI::GUIPaperdoll::UnregisterToken()
{
    ClearToken(L"Paperdoll");
}

// FUNCTION: 0x007B2230
void GUI::GUIPaperdoll::RemovePaperCreature()
{
    if (paperCreature.Get())
    {
        CCCreature *o = paperCreature.Get();
        if (o->HasAnimationModel() && p84 != 0)
        {
            paperCreature.Get()->ResetVisualState();
            if (flag6C != 0)
            {
                CCCreature *p = paperCreature.Get();
                if (p)
                {
                    delete p;
                }
            }
        }
        paperCreature.Set(0);
    }
}

// FUNCTION: 0x007B22A0
void GUI::GUIPaperdoll::SetOrientation(float *quaternion)
{
    float *dst = &creatureOrientation.x;
    dst[0] = quaternion[0];
    dst[1] = quaternion[1];
    dst[2] = quaternion[2];
    dst[3] = quaternion[3];
    if (paperCreature.Get() != 0)
    {
        CCObject *obj = paperCreature.Get();
        void *model = obj->CCObject::GetCurrentModel();
        char *o = model ? (char *)model - 8 : 0;
        ((Graphics::IBaseObject *)(o + 8))->SetOrientation(&creatureOrientation);
    }
}

// FUNCTION: 0x007B2310
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage(void *msg)
{
    float scale = (float)g_graphics->field48;
    float angle = (float)(scale * rotationSpeed * 0.0010000000474974513);
    Quaternion local20;
    Quaternion local10;
    Quaternion *quaternion = &creatureOrientation;
    Quaternion *t = Quaternion::FromYawPitchRoll(&local20, angle, 0.0f, 0.0f);
    Quaternion *r = Quaternion::Multiply(&local10, *quaternion, *t);
    quaternion->x = r->x;
    quaternion->y = r->y;
    quaternion->z = r->z;
    quaternion->w = r->w;
    SetOrientation(&quaternion->x);
    return true;
}

// FUNCTION: 0x007B23A0
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage(void *msg)
{
    Quaternion qa;
    float a = (float)g_graphics->field48;
    Quaternion *quat = &creatureOrientation;
    float yaw = (float)(-a * rotationSpeed * 0.0010000000474974513);
    Quaternion *r = Quaternion::FromYawPitchRoll(&qa, yaw, 0.0f, 0.0f);
    Quaternion product;
    Quaternion *p = Quaternion::Multiply(&product, *quat, *r);
    quat->x = p->x;
    quat->y = p->y;
    quat->z = p->z;
    quat->w = p->w;
    SetOrientation(&quat->x);
    return true;
}

// FUNCTION: 0x007B2430
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage(void *msg)
{
    typedef Vector3 *(Quaternion::*XAxisWithResult)(Vector3 *);
    typedef Quaternion *(Quaternion::*ConjugateWithResult)(Quaternion *);

    float *m = (float *)msg;
    if (cameraBlendActive != 0)
    {
        cameraBlendActive = 0;
        cameraBlendElapsed = (float)((double)s_cameraBlendExtraSeconds + 4.0);
        g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraTargetPosition, 0.0f, 0);
        g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraTargetOrientation, 0.0f, false);
    }
    __declspec(align(16)) Quaternion local30;
    __declspec(align(16)) Quaternion local50;
    __declspec(align(16)) Quaternion local40;
    Quaternion *r =
        Quaternion::Multiply(&local50, creatureOrientation, *Quaternion::FromYawPitchRoll(&local40, -m[1], 0.0f, 0.0f));
    CopyQuat(&creatureOrientation, r);
    SetOrientation(&creatureOrientation.x);
    if (attr144.Get() == 1)
    {
        float local54 = m[2];
        if (-60.0 > local54 + cameraPitch)
        {
            local54 = (float)(-60.0 - cameraPitch);
        }
        else if (10.0 < local54 + cameraPitch)
        {
            local54 = (float)(10.0 - cameraPitch);
        }
        cameraPitch = local54 + cameraPitch;
        local54 = (float)(local54 * 0.017453279346227646);
        local40.FromAxisAngle(
            &Vector3::Normalized(
                 (Vector3 *)&local30,
                 (cameraOrientation.*reinterpret_cast<XAxisWithResult>(static_cast<void (Quaternion::*)(float *)>(
                                         &Quaternion::GetXAxis)))((Vector3 *)&local50))
                 ->x,
            local54);
        _mm_store_ps(&cameraPosition.x, _mm_sub_ps(_mm_load_ps(&cameraPosition.x), _mm_load_ps(&cameraPivot.x)));
        Vector3 *rv = Quaternion::RotateVector((Vector3 *)&local30, &local40, (const Vector3 *)&cameraPosition);
        _mm_store_ps(&cameraPosition.x, _mm_load_ps(&rv->x));
        _mm_store_ps(&cameraPosition.x, _mm_add_ps(_mm_load_ps(&cameraPivot.x), _mm_load_ps(&cameraPosition.x)));
        Quaternion *mq = Quaternion::Multiply(&local30, local40, cameraOrientation);
        CopyQuat(&cameraOrientation, mq);
        if (paperdollMode == 1)
        {
            g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0.0f, 0);
            g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0.0f, false);
            return true;
        }
        if (sceneCamera != 0)
        {
            CopyQuat(&local50, &cameraOrientation);
            __declspec(align(16)) Quaternion tail2;
            Quaternion *t2 = Quaternion::FromYawPitchRoll(&local30, 0.0f, 90.0f, 0.0f);
            Quaternion *p = Quaternion::Multiply(&tail2, local50, *t2);
            CopyQuat(&local50, p);
            Quaternion *c = (local50.*reinterpret_cast<ConjugateWithResult>(&Quaternion::Conjugate))(&tail2);
            CopyQuat(&local50, c);
            sceneCamera->SetPositionOrientation(&cameraPosition.x, &local50.x);
        }
    }
    return true;
}

// FUNCTION: 0x007B2AF0
void GUI::GUIPaperdoll::UpdateCharacterPortrait()
{
    SaveGame *saveGame = g_clientExoApp->saveGame;
    if (saveGame != 0)
    {
        saveGame->CreateCharacterFolder();
    }
    if (paperCreature.Get() != 0)
    {
        if (paperCreature.Get()->portraitRenderer != 0)
        {
            PortraitRenderer *p = paperCreature.Get()->portraitRenderer;
            p->SavePortraitImage(0);
            paperCreature.Get()->portraitRenderer->UpdateGraphicsObject();
        }
        ECBase::ECString hero("hero");
        CClientExoApp *app = g_clientExoApp;
        if (app != 0 && app->GetParty() != 0 && app->saveGame != 0)
        {
            if (saveGame != 0)
            {
                hero = saveGame->characterFolderName;
            }
            ECBase::ECString out;
            {
                ECBase::ECString::Format(&out, L"%ls%ls\\%ls.jpg", FindAliasCStr(L"PLAYERS"), FolderCStr(app),
                                         hero.c_str());
            }
            if (paperdollMode == 1)
            {
                g_graphics->GetRenderer();
            }
            if (screenshotPaperdoll != 0)
            {
                ((Renderer::Renderer *)screenshotPaperdoll->p84->offscreenTarget)
                    ->QueueScreenshot(
                        Renderer::ShaderParameter(out, 4, 0, Renderer::ShaderParameter::Vec4I(), 0, 1, -1));
                ((Renderer::Renderer *)screenshotPaperdoll->p84->offscreenTarget)->SaveQueuedScreenshots();
            }
        }
    }
}

// FUNCTION: 0x007B2D80
void GUI::GUIPaperdoll::SetModelParts3And4Flag(bool flag)
{
    CCCreature *o = *paperCreature.GetValueAddress();
    AnimBaseWield *w = (AnimBaseWield *)o->GetAnimation();
    if (w != 0 && (w->flags & 2) != 0)
    {
        for (int i = 3; i < 5; ++i)
        {
            Graphics::IBaseObject *x = w->GetWeapon(i);
            if (x != 0)
            {
                if (flag)
                    x->SetFlagBits(1);
                else
                    x->ClearFlagBits(1);
            }
        }
    }
}

// FUNCTION: 0x007B3310
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollLeftMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<RotatePaperdollLeftMessage, &GUIPaperdoll::HandleMessage, bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage>();
    if ((RotatePaperdollLeftMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollLeftMessage::GetType::s_guard |= 1;
        RotatePaperdollLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&RotatePaperdollLeftMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007B3390
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollRightMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<RotatePaperdollRightMessage, &GUIPaperdoll::HandleMessage, bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage>();
    if ((RotatePaperdollRightMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollRightMessage::GetType::s_guard |= 1;
        RotatePaperdollRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&RotatePaperdollRightMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007B3410
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<RotatePaperdollCameraMessage, &GUIPaperdoll::HandleMessage,
                              bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage>();
    if ((RotatePaperdollCameraMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollCameraMessage::GetType::s_guard |= 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&RotatePaperdollCameraMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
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

// FUNCTION: 0x007B38A0
void GUI::GUIPaperdoll::UpdateCamera(int preset)
{
    static float s_pitchDegrees = -10.0f, s_fovChargen = 45.0f, s_fovOutsideChargen = 40.0f, s_headSideOffset = -0.19f,
                 s_headHeightOffset = -0.05f, s_headDistance = 0.65f, s_yawDegrees = 180.0f, s_bodyShiftScale = -0.7f,
                 s_fitMargin = 1.1f, s_cameraHeightOffset = 0.0f;
    static float *const s_cameraHeightOffsetPtr = &s_cameraHeightOffset;
    static const float s_cameraFarDistance = 200.0f, s_charGenSubjectHeight = 1.9f, s_shaleSubjectHeight = 2.1f;

    struct __declspec(align(16)) CameraWorkspace
    {
        Math::Vector4f origin;
        Math::Vector4f ignored;
        Math::Vector4f bottom;
        __declspec(align(16)) Vector3 bodyDir, headDir, bodyAxis;
        Math::Vector4f bodyRotated;
        __declspec(align(16)) Vector3 depthDirection, widthDirection, headAxis;
        __declspec(align(16)) Quaternion bodyRotation;
        Math::Vector4f widthDifference;
        Quaternion conjugate, headRotation;
        Math::Vector4f depthDifference;
        Math::Vector4f headRotated;

        // the corner output no longer needed holds the half subject height
        __forceinline double &HalfHeight()
        {
            return *reinterpret_cast<double *>(&ignored);
        }
    } work;

    struct ViewScalars
    {
        float offset, fov;
    } view;
    attr144.Set(preset);
    cameraPitch = s_pitchDegrees;
    view.fov = g_clientExoApp->gameModeController->GetGameMode() == 11 ? s_fovChargen : s_fovOutsideChargen;
    if (preset)
    {
        if (!paperCreature.Get())
            return;
        view.offset = s_headSideOffset;
        if (paperdollMode != 1)
            view.offset = 0;
        cameraTargetOrientation = *Quaternion::FromYawPitchRoll(&work.headRotation, s_yawDegrees, cameraPitch, 0);
        work.origin.x = 0;
        work.origin.y = 0;
        work.origin.z = 0;
        work.origin.w = 1;
        paperCreature.Get()->HeadTransform(&work.origin.x);
        cameraPivot.NormalizedW(&work.origin.x);
        CopyCameraVector(cameraTargetPosition, creaturePosition);
        cameraTargetPosition.z = cameraPivot.z + s_headHeightOffset;
        work.headDir.x = 0;
        work.headDir.y = s_headDistance;
        work.headDir.z = 0;
        cameraTargetPosition.v =
            _mm_sub_ps(cameraTargetPosition.v,
                       Quaternion::RotateVector(&work.headRotated, &cameraTargetOrientation, &work.headDir)->v);
        Vector3 *axis = cameraTargetOrientation.GetXAxis(&work.headAxis);
        {
            Math::Vector4f side;
            ScaleCameraAxis(&side, axis, view.offset);
            cameraTargetPosition.v = _mm_sub_ps(cameraTargetPosition.v, side.v);
        }
        SetModelParts3And4Flag(false);
    }
    else
    {
        float depth, height;
        struct
        {
            float unused, width;
        } extent;
        GameModeController *controller = g_clientExoApp->gameModeController;
        depth = 0;
        extent.width = 0;
        view.offset = 0;
        if (controller->GetGameMode() == 11)
            height = s_charGenSubjectHeight;
        else if (sourceCreature && HasCreatureTag(sourceCreature->tagText, L"gen00fl_shale"))
        {
            height = s_shaleSubjectHeight;
            view.offset = -0.1f;
        }
        else if (sourceCreature && sourceCreature->appearance && sourceCreature->appearance->GetAppearanceType() == 14)
            height = 3.8f;
        else
        {
            if (!paperCreature.Get() || !paperCreature.Get()->GetAnimation() ||
                !paperCreature.Get()->GetAnimation()->modelLods->currentModel)
                return;
            Math::Vector4f right;
            work.origin.x = 0;
            work.origin.y = 0;
            work.origin.z = 0;
            work.origin.w = 1;
            work.bottom.w = 1;
            right.w = 1;
            work.ignored.w = 1;
            work.bottom.x = 0;
            work.bottom.y = 0;
            work.bottom.z = 0;
            right.x = 0;
            right.y = 0;
            right.z = 0;
            work.ignored.x = 0;
            work.ignored.y = 0;
            work.ignored.z = 0;
            paperCreature.Get()->GetAnimation()->modelLods->currentModel->GetWorldBoundingBoxCorners(
                &work.origin, &work.bottom, &right, &work.ignored, &work.ignored, &work.ignored, &work.ignored,
                &work.ignored);
            height = (float)(AppearanceHeight(paperCreature.Get()->appearance) * 1.100000023841858);
            depth = BoundsExtent(work.origin, work.bottom, work.depthDifference, work.depthDirection);
            extent.width = BoundsExtent(work.origin, right, work.widthDifference, work.widthDirection);
        }
        work.HalfHeight() = height * 0.5;
        height = (float)(view.fov * 0.017453279346227646 * 0.5);
        height = (float)tan(height);
        height = (float)(work.HalfHeight() / height);
        height = height * s_fitMargin;
        height = (float)(height + depth * 0.5);
        if (paperdollMode == 0 && paperCreature.Get() && paperCreature.Get()->appearance)
        {
            ECBase::ECString race;
            g_rules->GetString(2, paperCreature.Get()->appearance->GetAppearanceType(), 0x364f5082, &race);
            if (race == L"C")
            {
                Graphics::RenderTarget *__restrict viewport = p80->GetRenderTarget();
                if (viewport)
                {
                    double metric;
                    metric = viewport->GetWidth();
                    depth = (float)(metric / viewport->GetHeight());
                    metric = extent.width * 0.5;
                    depth = (float)(depth * view.fov * 0.017453279346227646 * 0.5);
                    depth = (float)tan(depth);
                    depth = (float)(metric / depth);
                    depth = (float)(depth + extent.width * 0.4000000059604645);
                    if (depth > height)
                        height = depth;
                }
            }
        }
        float shift = s_bodyShiftScale;
        if (paperdollMode != 1)
            shift = 0;
        cameraTargetOrientation = *Quaternion::FromYawPitchRoll(&work.bodyRotation, s_yawDegrees, cameraPitch, 0);
        CopyCameraVector(cameraTargetPosition, creaturePosition);
        cameraTargetPosition.z =
            (float)(*s_cameraHeightOffsetPtr + work.HalfHeight() + view.offset + cameraTargetPosition.z);
        work.bodyDir.x = 0;
        work.bodyDir.y = height;
        work.bodyDir.z = 0;
        cameraTargetPosition.v =
            _mm_sub_ps(cameraTargetPosition.v,
                       Quaternion::RotateVector(&work.bodyRotated, &cameraTargetOrientation, &work.bodyDir)->v);
        Vector3 *axis = cameraTargetOrientation.GetXAxis(&work.bodyAxis);
        {
            Math::Vector4f side;
            ScaleCameraAxis(&side, axis, shift);
            cameraTargetPosition.v = _mm_sub_ps(cameraTargetPosition.v, side.v);
        }
        CopyCameraVector(cameraPivot, creaturePosition);
        cameraPivot.z = (float)(view.offset + work.HalfHeight() + cameraPivot.z);
    }
    if (paperdollMode == 1)
    {
        g_clientExoApp->gameModeController->cameraRig->SetFOV(view.fov, 0, 0);
        if (snapNextCameraPreset == 1)
        {
            CopyCameraVector(cameraPosition, cameraTargetPosition);
            cameraOrientation = cameraTargetOrientation;
            cameraBlendActive = 0;
            snapNextCameraPreset = 0;
            g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0, 0);
            g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0, false);
        }
        else
        {
            cameraBlendActive = 1;
            cameraBlendElapsed = 0;
        }
    }
    else
    {
        CopyCameraVector(cameraPosition, cameraTargetPosition);
        cameraOrientation = cameraTargetOrientation;
        Quaternion orientation = cameraOrientation;
        orientation = *Quaternion::Multiply((Quaternion *)&work.bodyRotated, orientation,
                                            *Quaternion::FromYawPitchRoll((Quaternion *)&work.bodyAxis, 0, 90, 0));
        orientation = *orientation.Conjugate(&work.conjugate);
        if (sceneCamera)
        {
            sceneCamera->SetPositionOrientation(&cameraPosition.x, &orientation.x);
            float radians = (float)(view.fov * 0.017453279346227646);
            sceneCamera->SetFieldOfView(radians);
            sceneCamera->SetNearFar(0.1f, s_cameraFarDistance);
            Graphics::RenderTarget *viewport = p80->GetRenderTarget();
            if (viewport)
                sceneCamera->SetViewport(0, 0, viewport->GetWidth(), viewport->GetHeight());
        }
    }
}

// FUNCTION: 0x007B4210
void GUI::GUIPaperdoll::LoadHeadFromCharFile(void *fileName)
{
    if (paperCreature.Get())
    {
        if (paperCreature.Get() && paperCreature.Get())
        {
            CCObject *o = paperCreature.Get();
            Graphics::IBaseObject *model = (Graphics::IBaseObject *)o->CCObject::GetCurrentModel();
            model->ClearMorph();
        }
        ResetMorphEditor();
        Resources res = Resources::Find(fileName, DAT_00AF046C);
        if (!res.resource)
            return;
        {
            unsigned sz = res.Size();
            Gff4::ImageView iv;
            iv.data = res.Data();
            iv.size = sz;
            if (iv.data && sz > 0x1c && *(int *)iv.data == 0x20464647 && ((int *)iv.data)[1] == 0x302e3456)
            {
                Gff4::StructReader root;
                iv.GetRootStructReader(&root);
                Gff4::StructReader head = root.ReadStructById(Gff4::FieldId::CharMOP);
                LoadHeadPresetFile(&head, false);
                ReadTextStorage text(&root, Gff4::FieldId::CharHeadName, ECBase::ECString());
                int idx = GetHeroRaceGenderIndex();
                void *cfg = CharGenMorphConfig::Get();
                ECBase::ECDynArray<ECBase::ECString> *vec =
                    (ECBase::ECDynArray<ECBase::ECString> *)((char *)cfg + (idx + 1) * 16);
                for (unsigned i = 0; i < vec->size(); ++i)
                {
                    if ((*vec)[i] == *(ECBase::ECString *)&text)
                    {
                        headPreset = (float)i;
                        break;
                    }
                }
                ReadSlidersFromRecipe();
                KeepNonSliderTargets();
                BuildAndApplyHeadMorph(0);
                if (lister2d0)
                    lister2d0->_purecall();
            }
        }
    }
}

// FUNCTION: 0x007B49B0
bool GUI::GUIPaperdoll::HandleMessage_SetCameraPresetMessage(const ::SetCameraPresetMessage *msg)
{
    UpdateCamera(msg->unk4);
    return true;
}

// FUNCTION: 0x007B4AF0
void GUI::GUIPaperdoll::RegisterHandler_SetCameraPresetMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<SetCameraPresetMessage, &GUIPaperdoll::HandleMessage,
                              bool (GUIPaperdoll::*)(const ::SetCameraPresetMessage *),
                              &GUIPaperdoll::HandleMessage_SetCameraPresetMessage>();
    if ((SetCameraPresetMessage::GetType::s_guard & 1) == 0)
    {
        SetCameraPresetMessage::GetType::s_guard |= 1;
        SetCameraPresetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&SetCameraPresetMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007B4BB0
void GUI::GUIPaperdoll::Update(float dt)
{
    if (attr144.Get() != 1)
    {
        idleAnimationTimer = idleAnimationTimer - dt;
    }
    if (idleAnimationTimer <= 0.0f)
    {
        int r = RandMod(5) + 0x280;
        if (paperCreature.Get() != 0)
        {
            paperCreature.Get()->Play(r, 1.0f, -2.0f, 1);
        }
        unsigned int u = RandModU(0x28);
        idleAnimationTimer = (float)((float)u + 10.0 + idleAnimationTimer);
    }
    if (paperCreature.Get() != 0)
    {
        paperCreature.Get()->DispatchAnimationEvents(false);
    }
    if (paperdollMode == 1)
    {
        if (cameraBlendActive != 0)
        {
            Math::Vector4f *pCur = &cameraPosition;
            Math::Vector4f *pTgt = &cameraTargetPosition;
            float d = Math::Vector4f::DistanceSquared(pTgt, pCur);
            if (!(d < 1e-6f))
            {
                float v = cameraBlendElapsed + dt;
                cameraBlendElapsed = v;
                float lim = (float)(s_cameraBlendExtraSeconds + 4.0);
                if (v > lim)
                {
                    _mm_store_ps(&pCur->x, _mm_load_ps(&pTgt->x));
                    Quaternion *o1 = &cameraOrientation;
                    o1->x = cameraTargetOrientation.x;
                    o1->y = cameraTargetOrientation.y;
                    o1->z = cameraTargetOrientation.z;
                    o1->w = cameraTargetOrientation.w;
                    cameraBlendActive = 0;
                    cameraBlendElapsed = 0.0f;
                    g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0.0f, 0);
                    g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0.0f, false);
                }
                else
                {
                    v = (float)(v / (s_cameraBlendExtraSeconds + 4.0));
                    Math::Vector4f tmp;
                    float *lp = Vector3::Lerp(&tmp.x, &pCur->x, &pTgt->x, v);
                    _mm_store_ps(&pCur->x, _mm_load_ps(lp));
                    Quaternion *o2 = &cameraOrientation;
                    Quaternion *q = Quaternion::Slerp((Quaternion *)&tmp, o2, &cameraTargetOrientation, v);
                    o2->x = q->x;
                    o2->y = q->y;
                    o2->z = q->z;
                    o2->w = q->w;
                    g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0.0f, 0);
                    g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0.0f, false);
                }
            }
        }
        CCModule *module = g_clientExoApp->GetModule();
        module->overrideArea->Update(dt);
    }
    VfxManager::Get()->Update(dt, true);
    g_lodManager.Update(dt);
    if (commands.InlineSize() != 0)
    {
        CommandAt0(commands)->Execute();
        if (!CommandAt0(commands)->busy)
        {
            if (lastMorph == CommandAt0(commands))
                lastMorph = 0;
            Command *c = CommandAt0(commands);
            if (c)
                delete c;
            commands.RemoveAt(0);
        }
    }
}

// FUNCTION: 0x007B70C0
bool GUI::GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage *msg)
{
    typedef Map<unsigned int, int> AttributeMap;
    AttributeMap::Iterator lookup;
    {
        AttributeMap::Iterator tmp = tree.TryFind(msg->attributeId);
        lookup = tmp;
    }
    if (!lookup.valid)
    {
        std::pair<const unsigned int, int> entry(msg->attributeId, msg->attributeDelta);
        tree.entries.insert(entry);
        return true;
    }
    AttributeMap::Tree::iterator &it = lookup.it;
    int &assigned = it->second;
    assigned = msg->attributeDelta + it->second;
    if (!it->second)
        tree.entries.erase(it);
    return true;
}

// FUNCTION: 0x007B79D0
void GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAttributeMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<CharGenAssignAttributeMessage, &GUIPaperdoll::HandleMessage,
                              bool (GUIPaperdoll::*)(const CharGenAssignAttributeMessage *),
                              &GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage>();
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenAssignAttributeMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007B8470
void GUI::GUIPaperdoll::Refresh(void *hero, bool loadPreset, bool noPoseSync)
{
    CCCreature *source = (CCCreature *)hero;
    creatureRequestId++;
    sourceCreature = source;
    if (hero != 0)
    {
        if (g_clientExoApp->gameModeController->GetGameMode() == 0xb)
        {
            source->modelBuildAllowed = false;
        }
        if (loadPreset)
        {
            ResetMorphEditor();
            headPreset = 0.0f;
            int race = GetHeroRaceGenderIndex();
            void *cfg = CharGenMorphConfig::Get();
            ECBase::ECDynArray<ECBase::ECString> *presets =
                (ECBase::ECDynArray<ECBase::ECString> *)((char *)cfg + (race + 1) * 16);
            ECBase::ECString *name = (ECBase::ECString *)presets->At((unsigned int)headPreset);
            LoadHeadPresetByName(name);
            ReadSlidersFromRecipe();
            KeepNonSliderTargets();
            if (lister2d0 != 0)
            {
                lister2d0->_purecall();
            }
            commands.push_back(new CommandCreateMorph(creatureRequestId, source, this));
        }
        hero = new CommandCreateCreature(creatureRequestId, source, this, loadPreset, noPoseSync);
        commands.push_back((Command *)hero);
    }
}

// FUNCTION: 0x007B8600
void GUI::GUIPaperdoll::RefreshPaperCreature(CAppearance *appearance)
{
    if (!appearance && sourceCreature)
    {
        appearance = sourceCreature->appearance;
        ResetMorphEditor();
    }

    if (!paperCreature.Get() || !sourceCreature)
        return;

    if (paperCreature.Get()->HasAnimationModel())
        paperCreature.Get()->ResetVisualState();

    GraphicsStructures::Object *previous = static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(paperCreature.Get()->CCObject::GetCurrentModel()));
    if (previous)
        previous->ClearMorph();

    paperCreature.Get()->SetUnavailableLevels(0xE);
    paperCreature.Get()->SetModelLodLevel(0);
    paperCreature.Get()->LoadAppearance(reinterpret_cast<int>(appearance), false, false, true);

    GraphicsStructures::Object *model = static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(paperCreature.Get()->CCObject::GetCurrentModel()));
    if (p84)
        model->DetachFromPhysicsScene(p84->GetPhysicsScene(0));
    {
        Math::Vector4f origin(0.0f, 0.0f, 0.0f);
        model->SetPlaceXYZ(&origin.x);
    }
    model->SetOrientation(&creatureOrientation);

    ECBase::ECDynArray<ECBase::ECString> names;
    CCCreature *creature = paperCreature.Get();
    if (creature->appearance != appearance)
    {
        appearance->HeadModels(&names, false, true);
        if (names.size() < 6)
            names.resize(6);
        morphRecipe->names = names;
    }

    if (p84)
    {
        paperCreature.Get()->ResetFade();
        CCCreature *sceneCreature = paperCreature.Get();
        sceneCreature->AddToScene(p84);
    }
    static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(paperCreature.Get()->CCObject::GetCurrentModel()))
        ->SetFlagBits(0x2000);
    BuildTattooList(&tattoos);
}

// FUNCTION: 0x007B8870
void GUI::GUIPaperdoll::RefreshSourceCreature()
{
    Refresh(sourceCreature, false, false);
}

// FUNCTION: 0x007B8880
bool GUI::GUIPaperdoll::HandleMessage_EquipmentChangedMessage(void *msg)
{
    typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        SelAttr;
    int owned = 0;
    volatile unsigned int local = 0;
    int raw[4];
    DragonAgeGUISystem *gui = (DragonAgeGUISystem *)(*(CClientExoApp *volatile *)&g_clientExoApp)->guiSystem;
    SelAttr *attr;
    if (gui != 0)
    {
        attr = &gui->selectedChar;
    }
    else
    {
        local = 0xffffffff;
        attr = new (raw) SelAttr((const unsigned int &)local);
        owned = 1;
    }
    unsigned int id = attr->Get();
    if (owned & 1)
    {
        ((SelAttr *)raw)->SelAttr::~SelAttr();
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        Refresh(creature, false, false);
    }
    return true;
}

// FUNCTION: 0x007B8900
bool GUI::GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage(void *param_1)
{
    int *abilityId = &static_cast<CharGenAssignAbilityMessage *>(param_1)->abilityId;
    if (*abilityId < 0)
    {
        vecF0.RemoveValue(-*abilityId);
        return true;
    }
    if (!vecF0.VectorContains(*abilityId))
    {
        vecF0.push_back(*abilityId);
    }
    return true;
}

// FUNCTION: 0x007B8D10
void GUI::GUIPaperdoll::Teardown()
{
    if (screenshotPaperdoll != 0)
    {
        delete screenshotPaperdoll;
        screenshotPaperdoll = 0;
    }
    if (sync310.target != 0)
    {
        sync310.MakeWeak();
    }
    if (paperCreature.Get() != 0)
    {
        if (paperCreature.Get()->HasAnimationModel())
        {
            paperCreature.Get()->ResetVisualState();
        }
        if (flag6C != 0)
        {
            CCCreature *o = paperCreature.Get();
            if (o != 0)
            {
                delete o;
            }
        }
        paperCreature.Set(0);
    }
    if (obj74 != 0)
    {
        if (p84 != 0)
        {
            p84->RemoveObject(obj74, false);
        }
        if (obj74 != 0)
        {
            delete obj74;
        }
        obj74 = 0;
    }
    if (obj70 != 0)
    {
        if (p84 != 0)
        {
            p84->RemoveObject(obj70, false);
        }
        if (obj70 != 0)
        {
            delete obj70;
        }
        obj70 = 0;
    }
    if (p84 != 0 && paperdollMode != 1)
    {
        g_graphics->RemoveOffscreenScene(p84);
        EclipseGame::Get()->DestroyScene(p84);
    }
    p84 = 0;
    if (p80 != 0)
    {
        Renderer::Renderer::Destroy(p80);
        p80 = 0;
    }
    if (sceneCamera != 0)
    {
        sceneCamera = 0;
    }
    if (paperdollMode == 1)
    {
        CCModule *m = g_clientExoApp->GetModule();
        if (m != 0)
        {
            m = g_clientExoApp->GetModule();
            if (m->overrideArea->sceneActive != 0)
            {
                g_clientExoApp->GetModule()->overrideArea->RestorePreviousActive();
            }
        }
    }
    tree.entries.clear();
    vecF0.Clear(false);
}

// FUNCTION: 0x007BAF70
void GUI::GUIPaperdoll::RegisterHandler_EquipmentChangedMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<EquipmentChangedMessage, &GUIPaperdoll::HandleMessage, bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_EquipmentChangedMessage>();
    if ((EquipmentChangedMessage::GetType::s_guard & 1) == 0)
    {
        EquipmentChangedMessage::GetType::s_guard |= 1;
        EquipmentChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&EquipmentChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007BAFF0
void GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAbilityMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<CharGenAssignAbilityMessage, &GUIPaperdoll::HandleMessage, bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage>();
    if ((CharGenAssignAbilityMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAbilityMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenAssignAbilityMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007BB080
void GUI::GUIPaperdoll::ShutdownInstance()
{
    Teardown();
}

// FUNCTION: 0x007BB090
bool GUI::GUIPaperdoll::HandleMessage_LoadSeededCharactersMessage(void *)
{
    ECBase::ECDynArray<CharData *> *characters = attr100.GetValueAddress();
    characters->DestroyAll(false);
    GUICharGen *scene = static_cast<GUICharGen *>(g_clientExoApp->guiSystem->Scene(1));
    if (scene && scene->paperdoll110)
    {
        DirectoryList files((ECFileAccess::DirectoryEntry()));
        ECBase::ECString directory(
            ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"SEEDEDCHARACTERS")));
        ECFileAccess::FindFiles(directory, "*.chr", files, true);
        DirectoryList::Cursor cursor;
        files.front(&cursor);
        const unsigned int count = files.size();
        AddSeededSource(L"SEEDEDCHARACTERS:");
        for (unsigned int i = 0; i < count; ++i)
        {
            CharData character;
            ECFileAccess::DirectoryEntry &entry = cursor.second ? *cursor.first : files.unkC;
            ReadCharFile(&entry.name, &character);
            AppendCharacter(*characters, new CharData(character));
            files.GetNext(&cursor);
        }
        ECResMan::Manager()->ReleaseSource(static_cast<const ECBase::ECString &>(L"SEEDEDCHARACTERS:"));
    }
    attr100.NotifyObservers();
    return true;
}

// FUNCTION: 0x007BB3A0
bool GUI::GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage(void *msg)
{
    ECBase::ECDynArray<CharData *> *seeded = attr100.GetValueAddress();
    GUICharGen *cg;
    if (((unsigned int *)msg)[1] < seeded->size())
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        cg = dynamic_cast<GUICharGen *>(gs->Scene(1));
        if (cg != 0 && cg->paperdoll110 != 0)
        {
            CharData charData;
            {
                ECBase::ECString name(L"SEEDEDCHARACTERS:");
                ECResMan::Manager()->AddSource(&name, false, 40000, 0, 0, 1, 0);
            }
            GUIPaperdoll::ReadCharFile(
                (*reinterpret_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))->a130.GetValueAddress(),
                &charData);
            CharGenSelectGenderMessage gender;
            gender.genderId = charData.a58.Get();
            GUIPaperdoll *p = cg->paperdoll110;
            CCCreature *q = p->sourceCreature;
            gender.creatureId = q->CGameObject_data.Get();
            gender.unk8 = 0;
            gender.rebuildPaperdoll = 0;
            cg->HandleMessage_CharGenSelectGenderMessage((int *)&gender);

            CharGenSelectRaceMessage race;
            p = cg->paperdoll110;
            q = p->sourceCreature;
            race.creatureId = q->CGameObject_data.Get();
            race.raceId = charData.a68.Get();
            race.unk8 = 0;
            race.rebuildPaperdoll = 0;
            cg->HandleMessage_CharGenSelectRaceMessage((int *)&race);

            CharGenSelectClassMessage cls;
            p = cg->paperdoll110;
            q = p->sourceCreature;
            cls.creatureId = q->CGameObject_data.Get();
            cls.classId = charData.a78.Get();
            cls.unk8 = 0;
            cls.rebuildPaperdoll = 0;
            cg->HandleMessage_CharGenSelectClassMessage((int *)&cls);

            CharGenSelectBackgroundMessage bg;
            p = cg->paperdoll110;
            q = p->sourceCreature;
            bg.creatureId = q->CGameObject_data.Get();
            bg.backgroundId = charData.a88.Get();
            bg.unk8 = 0;
            bg.rebuildPaperdoll = 1;
            cg->HandleMessage_CharGenSelectBackgroundMessage((int *)&bg);

            GUIPaperdoll *pd = cg->paperdoll110;
            pd->LoadHeadFromCharFile(
                (*reinterpret_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))->a130.GetValueAddress());

            ECBase::ECDynArray<SmartData::Attribute<float> > *attrs = charData.a114.GetValueAddress();
            if (attrs->RawFirst() != 0 && attrs->size() >= 7)
            {
                this->SetPortraitLookUpDown(((SmartData::Attribute<float> *)(*reinterpret_cast<CharData **>(
                                                                                 seeded->At(((unsigned int *)msg)[1])))
                                                 ->a114.GetValueAddress()
                                                 ->At(0))
                                                ->Get());
                this->SetPortraitTurnLeftRight(
                    ((SmartData::Attribute<float> *)(*reinterpret_cast<CharData **>(
                                                         seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(1))
                        ->Get());
                this->SetPortraitCameraDistance(
                    ((SmartData::Attribute<float> *)(*reinterpret_cast<CharData **>(
                                                         seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(2))
                        ->Get());
                this->SetPortraitMoveLeftRight(
                    ((SmartData::Attribute<float> *)(*reinterpret_cast<CharData **>(
                                                         seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(3))
                        ->Get());
                this->SetPortraitMoveUpDown(((SmartData::Attribute<float> *)(*reinterpret_cast<CharData **>(
                                                                                 seeded->At(((unsigned int *)msg)[1])))
                                                 ->a114.GetValueAddress()
                                                 ->At(4))
                                                ->Get());
                this->SetPortraitBackground(((SmartData::Attribute<float> *)(*reinterpret_cast<CharData **>(
                                                                                 seeded->At(((unsigned int *)msg)[1])))
                                                 ->a114.GetValueAddress()
                                                 ->At(5))
                                                ->Get());
                this->SetPortraitExpression(((SmartData::Attribute<float> *)(*reinterpret_cast<CharData **>(
                                                                                 seeded->At(((unsigned int *)msg)[1])))
                                                 ->a114.GetValueAddress()
                                                 ->At(6))
                                                ->Get());
                this->SavePortraitSettingsToPlayerChar();
            }
            {
                ECBase::ECString name(L"SEEDEDCHARACTERS:");
                ECResMan::Manager()->ReleaseSource(&name);
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007BB890
void GUI::GUIPaperdoll::Setup()
{
    unsigned index = 0;
    Teardown();
    if (paperdollMode == 1)
    {
        CCModule *module = g_clientExoApp->GetModule();
        p84 = module->overrideArea->scene;
        g_clientExoApp->gameModeController->cameraRig->SetCollisionMode(0, true);
        module = g_clientExoApp->GetModule();
        module->overrideArea->ActivateSavingPrevious();
        while (true)
        {
            module = g_clientExoApp->GetModule();
            unsigned count = reinterpret_cast<SharedCharacterStage *>(module->overrideArea)->GetObjectList().size();
            if (index >= count)
                break;
            module = g_clientExoApp->GetModule();
            CCWayPoint *waypoint = reinterpret_cast<CCWayPoint *>(
                reinterpret_cast<SharedCharacterStage *>(module->overrideArea)->GetObjectList()[index]);
            if (waypoint && waypoint->tagText == L"char_chargen")
            {
                float *angles = (float *)((char *)&waypoint->position + 0x10);
                creatureOrientation = Quaternion::FromYawPitchRoll(angles[0], angles[1], angles[2]);
                creaturePosition.v = waypoint->position.v;
                UpdateCamera(0);
                return;
            }
            ++index;
        }
        UpdateCamera(0);
        return;
    }
    if (renderTargetHandle.target == 0)
        return;
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    p80 = Renderer::Renderer::CreateForTexture(Graphics::GetDirectDriver(),
                                               *(const Multithreading::SynchSafePointer<void> *)&renderTargetHandle);
    p80->SetClearColor(ClearColorInit(0.0f, 0.0f, 0.0f, 1.0f));
    SetRendererFlag7C(p80, false);
    p84 = g_graphics->CreateScene();
    sceneCamera = new GraphicsStructures::SceneCamera(CameraNamePtr(L"SceneCamera"), false, 0);
    SetSceneRenderer(p84, p80);
    p84->SetCamera(sceneCamera, true, true);
    obj70 = g_graphics->CreateModelNode(L"el_lr_new_day2", L"paperdoll_lightrig", 0, 0, 0);
    obj74 = g_graphics->CreateModelNode(L"el_lp_outside_day", L"paperdoll_lightprobe", 0, 0, 0);
    p84->AddObject(obj70, 1);
    p84->AddObject(obj74, 1);
    graphics->AddOffscreenScene(p84);
    UpdateCamera(0);
}

// FUNCTION: 0x007BBE00
void GUI::GUIPaperdoll::RegisterHandler_LoadSeededCharactersMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<LoadSeededCharactersMessage, &GUIPaperdoll::HandleMessage, bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_LoadSeededCharactersMessage>();
    if ((LoadSeededCharactersMessage::GetType::s_guard & 1) == 0)
    {
        LoadSeededCharactersMessage::GetType::s_guard |= 1;
        LoadSeededCharactersMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&LoadSeededCharactersMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007BBE80
void GUI::GUIPaperdoll::RegisterHandler_UpdatePaperDollFromSeededCharacterMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<UpdatePaperDollFromSeededCharacterMessage, &GUIPaperdoll::HandleMessage,
                              bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage>();
    if ((UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard & 1) == 0)
    {
        UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard |= 1;
        UpdatePaperDollFromSeededCharacterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&UpdatePaperDollFromSeededCharacterMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007BBF80
void GUI::GUIPaperdoll::SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr)
{
    if (renderTargetHandle.target != 0)
    {
        renderTargetHandle.MakeWeak();
    }
    renderTargetHandle = handlePtr;
}

// FUNCTION: 0x007BBFF0
void GUI::GUIPaperdoll::SetMode(int mode)
{
    paperdollMode = mode;
    Setup();
}

// FUNCTION: 0x007BC110
void GUI::GUIPaperdoll::SetCreature(CCCreature *const source, bool loadHeadPreset, bool useCachedCreature, int arg)
{
    ResetMorphEditor();
    sourceCreature = source;
    if (source && p84)
    {
        if (useCachedCreature)
        {
            flag6C = false;
            bool alreadySelected = false;
            if (arg == 0 && creatureSelectionMode == 3)
                (volatile int &)arg = 3;
            creatureSelectionMode = arg;
            for (unsigned int i = 0; i < g_paperdollCreatures.size(); ++i)
            {
                if (PaperdollCreatureAt(i)->appearance->gender != source->appearance->gender)
                    continue;
                if (PaperdollCreatureAt(i)->appearance->dw54 != source->appearance->dw54)
                    continue;
                if (arg >= 3)
                {
                    CCCreatureStats *cachedStats = GetCreatureStats(g_paperdollCreatures[i])->Get();
                    CCCreatureStats *sourceStats = source->stats.Get();
                    if (cachedStats->GetClass() != sourceStats->GetClass())
                        continue;
                    cachedStats = GetCreatureStats(g_paperdollCreatures[i])->Get();
                    sourceStats = source->stats.Get();
                    if (cachedStats->GetBackground() != sourceStats->GetBackground())
                        continue;
                }
                if (paperCreature.Get() == g_paperdollCreatures[i])
                    alreadySelected = true;
                else
                {
                    RemovePaperCreature();
                    paperCreature.Set(g_paperdollCreatures[i]);
                }
                void *obj = paperCreature.Get()->CCObject::GetCurrentModel();
                GraphicsStructures::Object *model = obj ? (GraphicsStructures::Object *)((char *)obj - 8) : 0;
                arg = (int)paperCreature.Get();
                if (!(g_paperdollHeadMorphByCreature.GetOrDefault(*(unsigned int *)&arg) ==
                      *model->GetMorphSafePointer()))
                {
                    paperCreature.Get()->ResetVisualState();
                    model->ClearMorph();
                    arg = (int)paperCreature.Get();
                    CAppearance *appearance = paperCreature.Get()->appearance;
                    appearance->morphRef =
                        *(const Multithreading::SynchSafePointer<void> *)&g_paperdollHeadMorphByCreature.GetOrDefault(
                            *(unsigned int *)&arg);
                    paperCreature.Get()->SetAppearance(paperCreature.Get()->appearance, false, false, false);
                }
                else if (alreadySelected)
                    return;
                obj = paperCreature.Get()->CCObject::GetCurrentModel();
                model = obj ? (GraphicsStructures::Object *)((char *)obj - 8) : 0;
                ((Physics::ISimulatable *)((char *)model + 0xC))->DetachFromPhysicsScene(p84->GetPhysicsScene(0));
                paperCreature.Get()->ResetFade();
                paperCreature.Get()->AddToScene(p84);
                goto finish;
            }
            goto remove;
        }
        else
        {
            flag6C = true;
            creatureSelectionMode = arg;
            RemovePaperCreature();
            paperCreature.Set(new CCCreature(-1, 0, 1));
            CCCreature *src = sourceCreature;
            arg = src->appearance->appearanceType;
            CCCreature *target = paperCreature.Get();
            MovementController *movement = &target->movementController;
            movement->SetAppearanceType((unsigned short)arg, src->GetGender());
            unsigned int kind = sourceCreature->appearance->GetModelKind(0);
            paperCreature.Get()->CreateAnimBase(kind);
            struct
            {
                int a;
                int b;
            } key = {0, 11};
            paperCreature.Get()->scriptVariables.ForScript_SetLocalInt((const ScriptVariableKey *)&key, 1, 1, true);
            RefreshPaperCreature(0);
        }
    finish:
        paperCreature.Get()->SetTag(&g_paperCreatureTag);
        void *name = paperCreature.Get()->GetAnimation()->GetClipRootTreeName(1);
        if (name)
            paperCreature.Get()->GetAnimation()->SetBlendTreePriority(name, 0);
        paperCreature.Get()->Play(1, 1.0f, -1.0f, 1);
        if (paperdollMode == 1)
        {
            void *o = paperCreature.Get()->CCObject::GetCurrentModel();
            GraphicsStructures::Object *m = o ? (GraphicsStructures::Object *)((char *)o - 8) : 0;
            ((Graphics::IBaseObject *)((char *)m + 8))->SetPlaceXYZ(&creaturePosition.x);
            ((Graphics::IBaseObject *)((char *)m + 8))->SetOrientation(&creatureOrientation);
        }
        UpdateCamera(0);
        if (!useCachedCreature && loadHeadPreset)
            LoadHeadPreset(0.0f, true, false);
        return;
    }
remove:
    RemovePaperCreature();
}

// FUNCTION: 0x007BC600
void GUI::GUIPaperdoll::BindToMovie(void *movie)
{
    if (movie == 0)
    {
        SetTextureHandle(Multithreading::SynchSafePointer<int>(movie));
        return;
    }
    SetTextureHandle(((GuiMovie *)movie)->BindRenderTargetImage(L"paperdoll", renderTargetWidth, renderTargetHeight));
}

// FUNCTION: 0x007BC6C0
bool GUI::GUIPaperdoll::HandleMessage_UpdatePortraitMessage(void *msg)
{
    if (flagD9)
    {
        if (paperCreature.Get() != 0)
        {
            CCObject *obj = paperCreature.Get();
            void *m = obj->CCObject::GetCurrentModel();
            GraphicsStructures::Object *edi = m ? (GraphicsStructures::Object *)((char *)m - 8) : 0;
            CCCreature *c = paperCreature.Get();
            CAppearance *ebx = c->appearance;
            ebx->morphRef.operator=(*(const Multithreading::SynchSafePointer<void> *)edi->GetMorphSafePointer());
            CCCreature *u = paperCreature.Get();
            u->UpdatePortrait();
            Multithreading::SynchSafePointer<void> tmp(0);
            CCCreature *c2 = paperCreature.Get();
            CAppearance *ebx2 = c2->appearance;
            ebx2->morphRef.operator=(tmp);
        }
    }
    return true;
}

// FUNCTION: 0x007BC7B0
void GUI::GUIPaperdoll::Shutdown()
{
    IGUISystem *gs = g_clientExoApp->guiSystem;
    if (gs != 0)
    {
        GUICharGen *p = (GUICharGen *)gs->Scene(1);
        if (p != 0 && p->paperdoll110 != 0)
        {
            p->paperdoll110->RemovePaperCreature();
        }
    }
    g_paperdollCreatures.DeleteAllVirtual(0);
    g_paperdollHeadMorphByCreature.entries.clear();
    CharGen::ReleaseRims();
}

// FUNCTION: 0x007BC8E0
void GUI::GUIPaperdoll::RegisterHandler_UpdatePortraitMessage()
{
    Messages::Private::MessageHandler *h =
        AllocPaperdollHandler<UpdatePortraitMessage, &GUIPaperdoll::HandleMessage, bool (GUIPaperdoll::*)(void *),
                              &GUIPaperdoll::HandleMessage_UpdatePortraitMessage>();
    if ((UpdatePortraitMessage::GetType::s_guard & 1) == 0)
    {
        UpdatePortraitMessage::GetType::s_guard |= 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&UpdatePortraitMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x007BCAA0
GUI::GUIPaperdoll::~GUIPaperdoll()
{
    if (commands.InlineSize())
        commands[0]->Finish();
    commands.DeleteAllVirtual(false);
    Teardown();
    SetTextureHandle(Multithreading::SynchSafePointer<int>(0));
    attr100.GetValueAddress()->DestroyAll(false);
    attr100.NotifyObservers();
    delete headMorphModel;
    delete morphRecipe;
    delete morphSub2f8;
    s_pendingHeadMorph = 0;
}

// FUNCTION: 0x007BCD10
Messages::ClassInfo *GUI::GUIPaperdoll::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007BD030
void GUI::GUIPaperdoll::RegisterTokens()
{
    RegisterTokenObject(L"Paperdoll", this);
    AddNamedMember(L"PaperCreature", &paperCreature);
    AddNamedMember(L"CameraMode", &attr144);
    AddNamedMember(L"SeededCharacters", &attr100);
    AddNamedMember(L"HasTattoo", &attr154);
    RegisterMessageText<SetCameraPresetMessage>(L"SetCameraPresetMessage");
}

// FUNCTION: 0x007BD640
void GUI::GUIPaperdoll::RegisterMessageHandlers()
{
    GUIPaperdoll *self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_EquipmentChangedMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollLeftMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollRightMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollCameraMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_SetCameraPresetMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_UpdatePortraitMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_LoadSeededCharactersMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();
}

// FUNCTION: 0x007BD8F0
int GUI::GUIPaperdoll::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GUIPaperdoll::RegisterMessageHandlers();
    }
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

// FUNCTION: 0x007BDEE0
GUI::GUIPaperdoll::GUIPaperdoll(const GUIPaperdoll &other)
    : SmartObject(other), sourceCreature(other.sourceCreature), paperCreature(other.paperCreature),
      flag6C(other.flag6C), obj70(other.obj70), obj74(other.obj74), renderTargetHandle(other.renderTargetHandle),
      p80(other.p80), p84(other.p84), sceneCamera(other.sceneCamera), tokenObserver(other.tokenObserver),
      flagD8(other.flagD8), flagD9(other.flagD9), tree(other.tree), vecF0(other.vecF0), attr100(other.attr100),
      rotationSpeed(other.rotationSpeed), creatureOrientation(other.creatureOrientation),
      paperdollMode((CopyXYZ(creaturePosition, other.creaturePosition), other.paperdollMode)), attr144(other.attr144),
      attr154(other.attr154), cameraPitch(other.cameraPitch),
      cameraOrientation((CopyXYZ(cameraPosition, other.cameraPosition),
                         CopyXYZ(cameraTargetPosition, other.cameraTargetPosition),
                         CopyXYZ(cameraPivot, other.cameraPivot), other.cameraOrientation)),
      cameraTargetOrientation(other.cameraTargetOrientation), cameraBlendActive(other.cameraBlendActive),
      snapNextCameraPreset(other.snapNextCameraPreset), cameraBlendElapsed(other.cameraBlendElapsed),
      idleAnimationTimer(other.idleAnimationTimer), headMorphModel(other.headMorphModel), vec1D4(other.vec1D4),
      morphRecipe(other.morphRecipe), vec1E8(other.vec1E8), tattoos((CopyMorphSettings(*this, other), other.tattoos)),
      lister2d0(other.lister2d0), renderTargetWidth(other.renderTargetWidth),
      renderTargetHeight(other.renderTargetHeight), commands(other.commands), lastMorph(other.lastMorph),
      creatureRequestId(other.creatureRequestId), morphApplyRequestId(other.morphApplyRequestId),
      morphSub2f8(other.morphSub2f8), morphSub2fc(other.morphSub2fc), screenshotPaperdoll(other.screenshotPaperdoll),
      sync310(other.sync310), creatureSelectionMode(other.creatureSelectionMode)
{
}

// FUNCTION: 0x007BE420
SmartData::SmartObject *GUI::GUIPaperdoll::Clone()
{
    return new GUIPaperdoll(*this);
}

// FUNCTION: 0x007BFE10
GUI::GUIPaperdoll::GUIPaperdoll(int arg1, int arg2)
    : sourceCreature(0), paperCreature((CCCreature *)0), flag6C(0), obj70(0), obj74(0), renderTargetHandle(0), p80(0),
      p84(0), sceneCamera(0), tokenObserver((void *)&ScopedPathString(L"GUI.SelectedChar.Equipment").get(),
                                            new EquipmentChangedMessage(), this),
      flagD9(1), vecF0(0), attr100(ECBase::ECDynArray<CharData *>(0)), rotationSpeed(25.0f),
      creatureOrientation(Quaternion::FromYawPitchRoll(30.0f, 0.0f, 0.0f)), creaturePosition(0.0f, 0.0f, 0.0f),
      paperdollMode(0), attr144((int)0), attr154(false), cameraPitch(GUI::GUIPaperdoll::s_initialCameraPitch),
      cameraPosition(0.0f, 0.0f, 0.0f), cameraTargetPosition(0.0f, 0.0f, 0.0f), cameraPivot(0.0f, 0.0f, 0.0f),
      cameraOrientation(0.0f, 0.0f, 0.0f, 1.0f), cameraTargetOrientation(0.0f, 0.0f, 0.0f, 1.0f), cameraBlendActive(0),
      snapNextCameraPreset(1), cameraBlendElapsed(0.0f), idleAnimationTimer((float)((unsigned int)rand() % 40u) + 10.0),
      headMorphModel(0), vec1D4(0), morphRecipe(0), vec1E8(0), tattoos(0), lister2d0(0), renderTargetWidth(arg1),
      renderTargetHeight(arg2), commands(0), lastMorph(0), creatureRequestId(0), morphApplyRequestId(0), morphSub2f8(0),
      morphSub2fc(0), screenshotPaperdoll(0), sync310(0), creatureSelectionMode(0)
{
    memset(&mouthHeight, 0, 200);
    ResetMorphEditor();
}

// FUNCTION: 0x007C0190
void GUI::GUIPaperdoll::UpdateCharGenScreenshot()
{
    static unsigned s_screenshotIndex;
    if (paperCreature.Get() != 0)
    {
        if (screenshotPaperdoll == 0)
        {
            WideStringStream ss;
            {
                ss.stream.clear();
                ss.stream << L"CharGenScreenshot";
                unsigned value = s_screenshotIndex;
                s_screenshotIndex = value + 1;
                ss.stream.clear();
                ss.stream << value;
                sync310 = TexManager::TextureManager::Get()->CreateRenderTarget(ss.str(), 0x100, 0x200, 1, 3, 0, 1, 0);
            }
            if (sync310.target == 0)
            {
                return;
            }
            screenshotPaperdoll = new GUIPaperdoll(-1, -1);
            screenshotPaperdoll->flagD9 = 0;
            screenshotPaperdoll->SetTextureHandle(sync310);
            screenshotPaperdoll->Setup();
            screenshotPaperdoll->p84->drawEnabled = 0;
            SetPaperdollSceneFlag8C(screenshotPaperdoll, true);
            screenshotPaperdoll->p80->SetClearColor(ClearColorInit(0.0f, 0.0f, 0.0f, 0.0f));
        }
        CCObject *o = paperCreature.Get();
        Graphics::IBaseObject *mo = (Graphics::IBaseObject *)o->CCObject::GetCurrentModel();
        GraphicsStructures::Object *model = static_cast<GraphicsStructures::Object *>(mo);
        CCCreature *o2 = paperCreature.Get();
        CAppearance *m = o2->appearance;
        m->morphRef.operator=(*(const Multithreading::SynchSafePointer<void> *)model->GetMorphSafePointer());
        screenshotPaperdoll->SetCreature(paperCreature.Get(), false, false, 0);
        {
            Multithreading::SynchSafePointer<void> bc2((void *)0);
            CCCreature *o3 = paperCreature.Get();
            GetCreatureAppearance(o3)->morphRef.operator=(bc2);
        }
        screenshotPaperdoll->p84->drawOnce = 1;
    }
}

typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    PaperCreatureAttribute;
// The exe sets the paper creature through the attribute's vftable.
static __declspec(noinline) void SetPaperCreature(PaperCreatureAttribute &attribute, CCCreature *creature)
{
    attribute.Set(creature);
}

// NONMATCHING: 988 bytes differ; stack slot packing (head/new/creature temps share one slot in the exe), paperCreature.Set is a direct call here (virtual in the exe), gender widened with movzx
// FUNCTION: 0x007C0480
void ForScript_PreloadCharGen()
{
    CharGen::PreloadRims();
    CharGen::WaitForRims();
    C2DASource *table = g_rules->gdaStore->FindTable(0x125);
    if (table == 0)
        return;
    GUI::GUIPaperdoll paperdoll(-1, -1);
    Multithreading::SynchSafePointer<void> morphs[6];
    for (int row = 0; row < table->vf14(); ++row)
    {
        int code;
        table->GetIntByIndices(row, 0, &code);
        if (code <= 0)
            continue;
        ECBase::ECString templateName;
        table->GetStringByIndices(row, 1, &templateName);
        CAppearance appearance;
        if (!CAppearance::LoadFromCreatureTemplate(&appearance, &templateName))
            continue;
        int race = code / 1000;
        int head = (code % 1000) / 100;
        int skin = code % 10;
        int type;
        switch (race)
        {
        case 1:
            type = 3;
            break;
        case 2:
            type = 2;
            break;
        default:
            type = 15;
            break;
        }
        float headValue = (float)head;
        float skinValue = (float)skin;
        for (int g = 0; g < 2; ++g)
        {
            CCCreature *creature = new CCCreature(-1, 0, 1);
            creature->SetTag(&g_paperCreatureTag);
            appearance.SetUnk54(race);
            unsigned char gender = 2 - g;
            appearance.SetGender(gender);
            appearance.SetOriginalType(type);
            appearance.SizeFromAprBase(type);
            creature->SetRacialType(race);
            creature->SetGender(gender);
            creature->movementController.SetAppearanceType(appearance.appearanceType, appearance.gender);
            creature->CreateAnimBase(appearance.GetModelKind(0));
            creature->SetUnavailableLevels(14);
            creature->SetModelLodLevel(0);
            creature->stats.Get()->SetBase(0x1b, headValue, 0);
            creature->stats.Get()->SetBase(0x25, skinValue, 0);
            int varKey[2] = {0, 11};
            creature->scriptVariables.ForScript_SetLocalInt((const ScriptVariableKey *)varKey, 1, 1, true);
            creature->SetAppearance(&appearance, 0, 0, 1);
            reinterpret_cast<std::vector<int> &>(g_paperdollCreatures).push_back((int)creature);
            bool shared;
            if (skin == 1)
                shared = race == 2;
            else
                shared = skin == 2 && race == 1;
            int index = GUI::GUIPaperdoll::GetRaceGenderIndex(creature);
            if (morphs[index].target == 0 || shared)
            {
                ECBase::ECString preset = GUI::CharGenMorphConfig::Get()->headPresets[index][0];
                SetPaperCreature(paperdoll.paperCreature, creature);
                paperdoll.sourceCreature = creature;
                paperdoll.ResetMorphEditor();
                paperdoll.LoadHeadPresetByName(&preset);
                paperdoll.ReadSlidersFromRecipe();
                paperdoll.KeepNonSliderTargets();
                paperdoll.BuildAndApplyHeadMorph(1);
                SetPaperCreature(paperdoll.paperCreature, 0);
                paperdoll.sourceCreature = 0;
                if (creature->CCObject::GetCurrentModel() != 0 && !shared)
                {
                    void *m = creature->CCObject::GetCurrentModel();
                    GraphicsStructures::Object *model = m ? (GraphicsStructures::Object *)((char *)m - 8) : 0;
                    morphs[GUI::GUIPaperdoll::GetRaceGenderIndex(creature)] =
                        *(const Multithreading::SynchSafePointer<void> *)model->GetMorphSafePointer();
                }
            }
            else
            {
                creature->appearance->morphRef = morphs[GUI::GUIPaperdoll::GetRaceGenderIndex(creature)];
                creature->SetAppearance(creature->appearance, 0, 0, 1);
            }
            if (creature->CCObject::GetCurrentModel() != 0)
            {
                void *m = creature->CCObject::GetCurrentModel();
                GraphicsStructures::Object *model = m ? (GraphicsStructures::Object *)((char *)m - 8) : 0;
                ((Graphics::IBaseObject *)((char *)model + 8))->SetFlagBits(0x2000);
                g_paperdollHeadMorphByCreature.Insert((unsigned int)creature, *model->GetMorphSafePointer());
            }
        }
    }
}

// FUNCTION: 0x007FDB40
float GUI::GUIPaperdoll::GetEyeColor()
{
    return eyeColor;
}

// FUNCTION: 0x007FDB50
float GUI::GUIPaperdoll::GetEyeShadowColor()
{
    return eyeShadowColor;
}

// FUNCTION: 0x007FDB60
float GUI::GUIPaperdoll::GetEyeShadowIntensity()
{
    return eyeShadowIntensity;
}

// FUNCTION: 0x007FDB70
float GUI::GUIPaperdoll::GetEyeShape()
{
    return eyeShape;
}

// FUNCTION: 0x007FDB80
float GUI::GUIPaperdoll::GetNoseShape()
{
    return noseShape;
}

// FUNCTION: 0x007FDB90
float GUI::GUIPaperdoll::GetTattoo()
{
    return tattoo;
}

// FUNCTION: 0x007FDBA0
float GUI::GUIPaperdoll::GetTattooColor()
{
    return tattooColor;
}

// FUNCTION: 0x007FDBB0
float GUI::GUIPaperdoll::GetTattooIntensity()
{
    return tattooIntensity;
}

// FUNCTION: 0x007FDBC0
float GUI::GUIPaperdoll::GetEyebrows()
{
    return eyebrows;
}

// FUNCTION: 0x007FDBD0
float GUI::GUIPaperdoll::GetStubble()
{
    return stubble;
}

// FUNCTION: 0x007FDBE0
float GUI::GUIPaperdoll::GetEyebrowColor()
{
    return eyebrowColor;
}

// FUNCTION: 0x007FDBF0
float GUI::GUIPaperdoll::GetHeadPreset()
{
    return headPreset;
}

// FUNCTION: 0x007FDC00
float GUI::GUIPaperdoll::GetHair()
{
    return hair;
}

// FUNCTION: 0x007FDC10
float GUI::GUIPaperdoll::GetBeard()
{
    return beard;
}

// FUNCTION: 0x007FDC20
float GUI::GUIPaperdoll::GetHairColor()
{
    return hairColor;
}

// FUNCTION: 0x007FDC30
float GUI::GUIPaperdoll::GetSkinComplexion()
{
    return skinComplexion;
}

// FUNCTION: 0x007FDC40
float GUI::GUIPaperdoll::GetSkinTone()
{
    return skinTone;
}

// FUNCTION: 0x007FDC50
float GUI::GUIPaperdoll::GetBlushColor()
{
    return blushColor;
}

// FUNCTION: 0x007FDC60
float GUI::GUIPaperdoll::GetBlushIntensity()
{
    return blushIntensity;
}

// FUNCTION: 0x007FDC70
float GUI::GUIPaperdoll::GetLipColor()
{
    return lipColor;
}

// FUNCTION: 0x007FDC80
float GUI::GUIPaperdoll::GetLipIntensity()
{
    return lipIntensity;
}

// FUNCTION: 0x007FDC90
float GUI::GUIPaperdoll::GetPortraitExpressionMax()
{
    static float s_expressionMax;
    return s_expressionMax;
}

// FUNCTION: 0x007FDCA0
int GUI::GUIPaperdoll::GetRaceGenderIndex(CCCreature *creature)
{
    switch (creature->GetRacialType())
    {
    case 1:
        return (creature->GetGender() != ScriptConst::GENDER_MALE) + 2;
    case 2:
        return (creature->GetGender() != ScriptConst::GENDER_MALE) + 4;
    default:
        return creature->GetGender() != ScriptConst::GENDER_MALE;
    }
}

// FUNCTION: 0x007FDCF0
int GUI::GUIPaperdoll::GetHeroRaceGenderIndex()
{
    return GetRaceGenderIndex(sourceCreature);
}

// FUNCTION: 0x007FDD00
void GUI::GUIPaperdoll::GetMorphSliderScales(int id, float *lo, float *hi)
{
    *lo = 1.0f;
    *hi = 1.0f;
    switch (GetHeroRaceGenderIndex())
    {
    case 0:
        switch (id)
        {
        case 33:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 2:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 4:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 11:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 15:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.8f;
            break;
        case 18:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 19:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 20:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.4f;
            break;
        case 22:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 23:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 1.0f;
            *hi = 0.8f;
            break;
        case 26:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 27:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 28:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 29:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 31:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 32:
            *lo = 0.2f;
            *hi = 1.0f;
            break;
        }
        break;
    case 1:
        switch (id)
        {
        case 33:
            *lo = 0.6f;
            *hi = 0.4f;
            break;
        case 0:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 2:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 4:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 13:
            *lo = 1.0f;
            *hi = 0.7f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 16:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 17:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 19:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 20:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 23:
            *lo = 0.2f;
            *hi = 0.8f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 26:
            *lo = 0.2f;
            *hi = 0.8f;
            break;
        case 27:
            *lo = 0.3f;
            *hi = 0.8f;
            break;
        case 28:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 29:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        case 31:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 32:
            *lo = 0.2f;
            *hi = 1.0f;
            break;
        }
        break;
    case 2:
        switch (id)
        {
        case 33:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 6:
            *lo = 0.3f;
            *hi = 0.3f;
            break;
        case 12:
            *lo = 1.0f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 0.1f;
            *hi = 0.5f;
            break;
        case 21:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 24:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        }
        break;
    case 3:
        switch (id)
        {
        case 33:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 2:
            *lo = 0.8f;
            *hi = 1.0f;
            break;
        case 6:
            *lo = 0.6f;
            *hi = 0.3f;
            break;
        case 12:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 21:
            *lo = 0.8f;
            *hi = 0.6f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 23:
            *lo = 0.3f;
            *hi = 0.6f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 26:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        case 27:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        case 28:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 29:
            *lo = 0.3f;
            *hi = 1.0f;
            break;
        }
        break;
    case 4:
        switch (id)
        {
        case 33:
            *lo = 0.8f;
            *hi = 0.2f;
            break;
        case 0:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 2:
            *lo = 0.7f;
            *hi = 0.6f;
            break;
        case 4:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 11:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 16:
            *lo = 1.0f;
            *hi = 0.8f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.8f;
            *hi = 0.8f;
            break;
        case 19:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 20:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.6f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 26:
            *lo = 0.5f;
            *hi = 0.8f;
            break;
        case 27:
            *lo = 0.5f;
            *hi = 0.8f;
            break;
        case 28:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 29:
            *lo = 0.4f;
            *hi = 0.6f;
            break;
        case 31:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 32:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        }
        break;
    case 5:
        switch (id)
        {
        case 33:
            *lo = 0.4f;
            *hi = 0.3f;
            break;
        case 0:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 2:
            *lo = 0.5f;
            *hi = 1.0f;
            break;
        case 4:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 6:
            *lo = 0.5f;
            *hi = 0.3f;
            break;
        case 11:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        case 12:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 14:
            *lo = 1.0f;
            *hi = 0.5f;
            break;
        case 16:
            *lo = 0.6f;
            *hi = 1.0f;
            break;
        case 17:
            *lo = 1.0f;
            *hi = 0.6f;
            break;
        case 18:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 19:
            *lo = 0.8f;
            *hi = 0.5f;
            break;
        case 20:
            *lo = 0.6f;
            *hi = 0.8f;
            break;
        case 21:
            *lo = 0.6f;
            *hi = 0.6f;
            break;
        case 22:
            *lo = 0.6f;
            *hi = 0.3f;
            break;
        case 23:
            *lo = 0.2f;
            *hi = 0.5f;
            break;
        case 24:
            *lo = 0.5f;
            *hi = 0.4f;
            break;
        case 25:
            *lo = 0.6f;
            *hi = 0.4f;
            break;
        case 26:
            *lo = 0.2f;
            *hi = 1.0f;
            break;
        case 27:
            *lo = 0.3f;
            *hi = 0.6f;
            break;
        case 28:
            *lo = 0.4f;
            *hi = 0.8f;
            break;
        case 29:
            *lo = 0.3f;
            *hi = 0.5f;
            break;
        case 32:
            *lo = 0.4f;
            *hi = 1.0f;
            break;
        }
        break;
    }
}

// FUNCTION: 0x007FE330
void GUI::GUIPaperdoll::GetEyeShapeTargets(int shape, ECBase::ECString *outFace, ECBase::ECString *outLashes,
                                           float *outWeight)
{
    float local_120[24];
    const wchar_t *local_c0[48];

    local_120[0] = 1.0f;
    local_120[1] = 1.0f;
    local_120[2] = 1.0f;
    local_c0[0] = L"UHM_CHM_09a_0";
    local_c0[1] = L"ULM_CHM_09a_0";
    local_120[3] = 0.8f;
    local_c0[2] = L"UHM_CHM_10a_0";
    local_c0[3] = L"ULM_CHM_10a_0";
    local_120[4] = 0.7f;
    local_c0[4] = L"UHM_CHM_11a_0";
    local_120[6] = 0.7f;
    local_c0[5] = L"ULM_CHM_11a_0";
    local_c0[6] = L"UHM_CHM_12a_0";
    local_120[5] = 1.0f;
    local_c0[7] = L"ULM_CHM_12a_0";
    local_c0[8] = L"UHM_CHF_07a_0";
    local_c0[9] = L"ULM_CHF_07a_0";
    local_120[7] = 0.8f;
    local_c0[10] = L"UHM_CHF_08a_0";
    local_c0[11] = L"ULM_CHF_08a_0";
    local_120[8] = 0.6f;
    local_c0[12] = L"UHM_CHF_09a_0";
    local_120[11] = 0.6f;
    local_c0[13] = L"ULM_CHF_09a_0";
    local_120[12] = 0.6f;
    local_c0[14] = L"UHM_CHF_10a_0";
    local_120[14] = 0.6f;
    local_c0[15] = L"ULM_CHF_10a_0";
    local_120[23] = 0.6f;
    local_c0[16] = L"UHM_CDM_02a_0";
    local_c0[17] = L"ULM_CDM_02a_0";
    local_120[9] = 0.8f;
    local_c0[18] = L"UHM_CDM_03a_0";
    local_120[10] = 0.8f;
    local_c0[19] = L"ULM_CDM_03a_0";
    local_120[18] = 0.8f;
    local_c0[20] = L"UHM_CDM_04a_0";
    local_120[21] = 0.8f;
    local_c0[21] = L"ULM_CDM_04a_0";
    local_120[22] = 0.8f;
    local_c0[22] = L"UHM_CDM_05a_0";
    local_c0[23] = L"ULM_CDM_05a_0";
    local_120[13] = 0.7f;
    local_c0[24] = L"UHM_CDF_02a_0";
    local_120[15] = 0.7f;
    local_c0[25] = L"ULM_CDF_02a_0";
    local_120[16] = 0.7f;
    local_c0[26] = L"UHM_CDF_03a_0";
    local_120[17] = 0.7f;
    local_c0[27] = L"ULM_CDF_03a_0";
    local_120[19] = 0.7f;
    local_c0[28] = L"UHM_CDF_04a_0";
    local_120[20] = 0.7f;
    local_c0[29] = L"ULM_CDF_04a_0";
    local_c0[30] = L"UHM_CDF_05a_0";
    local_c0[31] = L"ULM_CDF_05a_0";
    local_c0[32] = L"UHM_CEM_03a_0";
    local_c0[33] = L"ULM_CEM_03a_0";
    local_c0[34] = L"UHM_CEM_04a_0";
    local_c0[35] = L"ULM_CEM_04a_0";
    local_c0[36] = L"UHM_CEM_05a_0";
    local_c0[37] = L"ULM_CEM_05a_0";
    local_c0[38] = L"UHM_CEM_06a_0";
    local_c0[39] = L"ULM_CEM_06a_0";
    local_c0[40] = L"UHM_CEF_02a_0";
    local_c0[41] = L"ULM_CEF_02a_0";
    local_c0[42] = L"UHM_CEF_03a_0";
    local_c0[43] = L"ULM_CEF_03a_0";
    local_c0[44] = L"UHM_CEF_04a_0";
    local_c0[45] = L"ULM_CEF_04a_0";
    local_c0[46] = L"UHM_CEF_05a_0";
    local_c0[47] = L"ULM_CEF_05a_0";

    int iVar1 = GetHeroRaceGenderIndex();
    outFace->Assign(local_c0[(shape + iVar1 * 4) * 2]);

    iVar1 = GetHeroRaceGenderIndex();
    outLashes->Assign(local_c0[(shape + iVar1 * 4) * 2 + 1]);

    iVar1 = GetHeroRaceGenderIndex();
    *outWeight = local_120[shape + iVar1 * 4];
}

// FUNCTION: 0x007FE610
int GUI::GUIPaperdoll::GetNoseShapeCount()
{
    int iVar1 = GetHeroRaceGenderIndex();
    switch (iVar1)
    {
    case 0:
    case 2:
    case 3:
    case 5:
        return 6;
    case 1:
        return 4;
    case 4:
        return 5;
    default:
        return 0;
    }
}

// FUNCTION: 0x007FE650
void GUI::GUIPaperdoll::GetNoseShapeTarget(int shape, ECBase::ECString *outName, float *outWeight)
{
    float weights[36];
    const wchar_t *names[36];

    weights[0] = 0.8f;
    weights[1] = 0.8f;
    weights[2] = 0.8f;
    weights[3] = 0.8f;
    names[0] = L"UH_CHM_04a_0";
    weights[4] = 1.0f;
    names[1] = L"UH_CHM_02a_0";
    weights[5] = 1.0f;
    names[2] = L"UH_CHM_01a_0";
    names[3] = L"UH_CHM_03a_0";
    weights[6] = 0.9f;
    names[4] = L"UH_CHM_05a_0";
    names[5] = L"UH_CHM_06a_0";
    weights[7] = 0.7f;
    names[6] = L"UH_CHF_02a_0";
    weights[9] = 0.7f;
    names[7] = L"UH_CHF_04a_0";
    names[8] = L"UH_CHF_01a_0";
    weights[8] = 0.8f;
    names[9] = L"UH_CHF_03a_0";
    names[10] = 0;
    weights[0xc] = 0.6f;
    names[11] = 0;
    weights[0xe] = 0.6f;
    names[12] = L"UH_CDM_04a_0";
    names[13] = L"UH_CDM_03a_0";
    weights[0xd] = 0.8f;
    names[14] = L"UH_CDM_08a_0";
    names[15] = L"UH_CDM_09a_0";
    weights[0xf] = 0.7f;
    names[16] = L"UH_CDM_01a_0";
    weights[0x11] = 0.7f;
    names[17] = L"UH_CDM_02a_0";
    names[18] = L"UH_CDF_06a_0";
    weights[0x10] = 1.0f;
    names[19] = L"UH_CDF_03a_0";
    names[20] = L"UH_CDF_05a_0";
    weights[0x12] = 0.1f;
    names[21] = L"UH_CDF_01a_0";
    names[22] = L"UH_CDF_01a_0";
    names[23] = L"UH_CDF_04a_0";
    weights[0x13] = 0.6f;
    names[24] = L"UH_CEM_04a_0";
    names[25] = L"UH_CEM_03a_0";
    weights[0x14] = 0.5f;
    names[26] = L"UH_CEM_05a_0";
    weights[0x16] = 0.5f;
    names[27] = L"UH_CEM_02a_0";
    names[28] = L"UH_CEM_01a_0";
    weights[0x15] = 0.7f;
    names[29] = 0;
    weights[0x18] = 0.7f;
    names[30] = L"UH_CEF_03a_0";
    names[31] = L"UH_CEF_02a_0";
    weights[0x17] = 0.6f;
    names[32] = L"UH_CEF_06a_0";
    weights[0x1c] = 0.6f;
    names[33] = L"UH_CEF_01a_0";
    names[34] = L"UH_CEF_04a_0";
    names[35] = L"UH_CEF_05a_0";
    *(int *)&weights[10] = 0;
    *(int *)&weights[0xb] = 0;
    weights[0x19] = 0.8f;
    weights[0x1a] = 0.8f;
    *(volatile int *)&weights[0x1d] = 0;
    weights[0x1b] = 0.8f;
    weights[0x1e] = 0.6f;
    weights[0x1f] = 0.7f;
    ((volatile float *)weights)[0x20] = 0.7f;
    ((volatile float *)weights)[0x21] = 0.8f;
    weights[0x22] = 0.8f;
    weights[0x23] = 0.8f;

    int iVar1 = GetHeroRaceGenderIndex();
    outName->Assign(names[shape + iVar1 * 6]);
    iVar1 = GetHeroRaceGenderIndex();
    *outWeight = weights[shape + iVar1 * 6];
}

// FUNCTION: 0x007FE900
float GUI::GUIPaperdoll::GetPortraitLookUpDown()
{
    return paperCreature.Get()->portraitProperties.Get()->f58;
}

// FUNCTION: 0x007FE920
float GUI::GUIPaperdoll::GetPortraitTurnLeftRight()
{
    return paperCreature.Get()->portraitProperties.Get()->f5c;
}

// FUNCTION: 0x007FE940
float GUI::GUIPaperdoll::GetPortraitCameraDistance()
{
    return paperCreature.Get()->portraitProperties.Get()->f60;
}

// FUNCTION: 0x007FE960
float GUI::GUIPaperdoll::GetPortraitMoveLeftRight()
{
    return paperCreature.Get()->portraitProperties.Get()->f64;
}

// FUNCTION: 0x007FE980
float GUI::GUIPaperdoll::GetPortraitMoveUpDown()
{
    return paperCreature.Get()->portraitProperties.Get()->f68;
}

// FUNCTION: 0x007FE9A0
float GUI::GUIPaperdoll::GetPortraitBackground()
{
    return paperCreature.Get()->portraitProperties.Get()->portraitTint.Get();
}

// FUNCTION: 0x007FE9C0
float GUI::GUIPaperdoll::GetPortraitExpression()
{
    return paperCreature.Get()->portraitProperties.Get()->expressionTime;
}

// FUNCTION: 0x007FE9E0
float GUI::GUIPaperdoll::SliderValueFromWeight(int id, float weight, bool invert, bool isSigned)
{
    float hi;
    GetMorphSliderScales(id, (float *)&id, &hi);
    float lo = *(float *)&id;
    if (isSigned)
    {
        if (weight < -0.001f)
        {
            if (invert)
                weight = lo - weight;
            return (float)(weight / lo < -1.0 ? -1.0 : weight / lo);
        }
        if (weight > s_morphWeightThreshold)
        {
            if (invert)
                weight = hi - weight;
            return (float)(weight / hi > 1.0 ? 1.0 : weight / hi);
        }
        return invert ? 1.0f : 0.0f;
    }
    if (lo + hi < 0.0010000000474974513)
    {
        return invert ? 1.0f : 0.0f;
    }
    double q = (weight + lo) / (lo + hi);
    float v = invert ? (float)(1.0 - (q + q)) : (float)((q + q) - 1.0);
    float c = -1.0 > v ? -1.0f : v;
    float r;
    if (1.0 < c)
        r = 1.0f;
    else
        r = -1.0 > v ? -1.0f : v;
    return r;
}

// FUNCTION: 0x007FEBB0
void GUI::GUIPaperdoll::SliderWeightFromValue(int id, float *value, bool invert, bool isSigned)
{
    float hi;
    GetMorphSliderScales(id, (float *)&id, &hi);
    float lo = *(float *)&id;
    if (isSigned)
    {
        if (*value < 0.0f)
        {
            *value = lo * *value;
            if (invert)
                *value = lo - *value;
        }
        else
        {
            *value = hi * *value;
            if (invert)
                *value = hi - *value;
        }
        return;
    }
    if (invert)
    {
        *value = (float)(hi - (*value + 1.0) * 0.5 * (lo + hi));
        return;
    }
    *value = (float)((*value + 1.0) * 0.5 * (lo + hi) - lo);
}

// FUNCTION: 0x007FEC70
__declspec(noinline) GUI::GUIPaperdoll::TattooEntry __cdecl FUN_007FEC70(ECBase::ECString name, int component)
{
    return GUI::GUIPaperdoll::TattooEntry(name, component);
}

// FUNCTION: 0x007FECF0
void GUI::GUIPaperdoll::SavePortraitSettingsToPlayerChar()
{
    float v;
    volatile int t1;
    volatile int t2;
    if (paperCreature.Get() == 0)
        return;
    Gff4::BlockRef local = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    if (local.block == 0)
        return;
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitPitch))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPitch, &q->f58);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitYaw))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitYaw, &q->f5c);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitDistance))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitDistance, &q->f60);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionH))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionH, &q->f64);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitPositionV))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitPositionV, &q->f68);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitTint))
    {
        v = paperCreature.Get()->portraitProperties.Get()->portraitTint.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitTint, &v);
    }
    if (local.HasField(Gff4::FieldId::SavegamePlayerPortraitExpression))
    {
        PortraitProperties *q = paperCreature.Get()->portraitProperties.Get();
        local.SetFloat(Gff4::FieldId::SavegamePlayerPortraitExpression, &q->expressionTime);
    }
}

// FUNCTION: 0x007FEED0
void GUI::GUIPaperdoll::ClearPlayerCharMorph()
{
    Gff4::BlockRef local_18 = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    Gff4::BlockRef local_c;
    if (local_18.block != 0)
    {
        local_18.GetStructFieldRef(&local_c, 0x4236);
        if (local_c.block != 0)
        {
            local_c.ResizeList(0);
        }
    }
}

// FUNCTION: 0x007FEF70
float GUI::GUIPaperdoll::GetMouthHeight()
{
    return SliderValueFromWeight(0, mouthHeight, false, true);
}

// FUNCTION: 0x007FEF90
float GUI::GUIPaperdoll::GetLipSize()
{
    return SliderValueFromWeight(1, lipSize, false, true);
}

// FUNCTION: 0x007FEFB0
float GUI::GUIPaperdoll::GetMouthWidth()
{
    return SliderValueFromWeight(2, mouthWidth, false, true);
}

// FUNCTION: 0x007FEFD0
float GUI::GUIPaperdoll::GetOverbiteUnderbite()
{
    return SliderValueFromWeight(3, overbiteUnderbite, false, true);
}

// FUNCTION: 0x007FEFF0
float GUI::GUIPaperdoll::GetEyeSpacing()
{
    return SliderValueFromWeight(4, eyeSpacing, false, true);
}

// FUNCTION: 0x007FF010
float GUI::GUIPaperdoll::GetEyeHeight()
{
    return SliderValueFromWeight(5, eyeHeight, false, true);
}

// FUNCTION: 0x007FF030
float GUI::GUIPaperdoll::GetEyeSize()
{
    return SliderValueFromWeight(6, eyeSize, false, true);
}

// FUNCTION: 0x007FF050
float GUI::GUIPaperdoll::GetCheekboneDepth()
{
    return SliderValueFromWeight(0xb, cheekboneDepth, false, true);
}

// FUNCTION: 0x007FF070
float GUI::GUIPaperdoll::GetCheekboneWidth()
{
    return SliderValueFromWeight(0xc, cheekboneWidth, false, true);
}

// FUNCTION: 0x007FF090
float GUI::GUIPaperdoll::GetCheekShallowFull()
{
    return SliderValueFromWeight(0xd, cheekShallowFull, true, true);
}

// FUNCTION: 0x007FF0B0
float GUI::GUIPaperdoll::GetCheekboneHeight()
{
    return SliderValueFromWeight(0xe, cheekboneHeight, false, true);
}

// FUNCTION: 0x007FF0D0
float GUI::GUIPaperdoll::GetCheekWidth()
{
    return SliderValueFromWeight(0xf, cheekWidth, false, true);
}

// FUNCTION: 0x007FF0F0
float GUI::GUIPaperdoll::GetBrowDepth()
{
    return SliderValueFromWeight(0x10, browDepth, false, true);
}

// FUNCTION: 0x007FF110
float GUI::GUIPaperdoll::GetBrowHeight()
{
    return SliderValueFromWeight(0x11, browHeight, false, true);
}

// FUNCTION: 0x007FF130
float GUI::GUIPaperdoll::GetChinHeight()
{
    return SliderValueFromWeight(0x12, chinHeight, false, true);
}

// FUNCTION: 0x007FF150
float GUI::GUIPaperdoll::GetChinDepth()
{
    return SliderValueFromWeight(0x13, chinDepth, false, true);
}

// FUNCTION: 0x007FF170
float GUI::GUIPaperdoll::GetChinWidth()
{
    return SliderValueFromWeight(0x14, chinWidth, false, true);
}

// FUNCTION: 0x007FF190
float GUI::GUIPaperdoll::GetJawWidth()
{
    return SliderValueFromWeight(0x15, jawWidth, false, true);
}

// FUNCTION: 0x007FF1B0
float GUI::GUIPaperdoll::GetBridgeDepth()
{
    return SliderValueFromWeight(0x16, bridgeDepth, false, true);
}

// FUNCTION: 0x007FF1D0
float GUI::GUIPaperdoll::GetBridgeWidth()
{
    return SliderValueFromWeight(0x17, bridgeWidth, false, true);
}

// FUNCTION: 0x007FF1F0
float GUI::GUIPaperdoll::GetNoseHeight()
{
    return SliderValueFromWeight(0x18, noseHeight, false, true);
}

// FUNCTION: 0x007FF210
float GUI::GUIPaperdoll::GetNoseDepth()
{
    return SliderValueFromWeight(0x19, noseDepth, false, true);
}

// FUNCTION: 0x007FF230
float GUI::GUIPaperdoll::GetTipWidth()
{
    return SliderValueFromWeight(0x1a, tipWidth, false, true);
}

// FUNCTION: 0x007FF250
float GUI::GUIPaperdoll::GetNoseSize()
{
    return SliderValueFromWeight(0x1b, noseSize, false, true);
}

// FUNCTION: 0x007FF270
float GUI::GUIPaperdoll::GetTipDepth()
{
    return SliderValueFromWeight(0x1c, tipDepth, false, true);
}

// FUNCTION: 0x007FF290
float GUI::GUIPaperdoll::GetNostrilWidth()
{
    return SliderValueFromWeight(0x1d, nostrilWidth, false, true);
}

// FUNCTION: 0x007FF2B0
float GUI::GUIPaperdoll::GetEarHeight()
{
    return SliderValueFromWeight(0x1f, earHeight, false, true);
}

// FUNCTION: 0x007FF2D0
float GUI::GUIPaperdoll::GetEarSize()
{
    return SliderValueFromWeight(0x20, earSize, false, false);
}

// FUNCTION: 0x007FF2F0
float GUI::GUIPaperdoll::GetNeckThickness()
{
    return SliderValueFromWeight(0x21, neckThickness, false, true);
}

// FUNCTION: 0x007FF310
void GUI::GUIPaperdoll::SetPortraitLookUpDown(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->f58 = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF350
void GUI::GUIPaperdoll::SetPortraitTurnLeftRight(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->f5c = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF390
void GUI::GUIPaperdoll::SetPortraitCameraDistance(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->f60 = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF3D0
void GUI::GUIPaperdoll::SetPortraitMoveLeftRight(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->f64 = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF410
void GUI::GUIPaperdoll::SetPortraitMoveUpDown(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->f68 = value;
    paperCreature.Get()->RenderPortrait();
}

// FUNCTION: 0x007FF450
void GUI::GUIPaperdoll::SetPortraitBackground(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->portraitTint.Set(value);

    if (g_clientExoApp->GetParty() != 0)
    {
        unsigned int hero = g_clientExoApp->GetParty()->GetHero();
        CCCreature *cr = (CCCreature *)g_clientExoApp->GetCreatureById(hero);
        if (cr != 0)
        {
            if (cr->portraitProperties.Get() != 0)
            {
                (*cr->portraitProperties.GetValueAddress())->portraitTint.Set(value);
            }
        }
    }
}

// FUNCTION: 0x007FF4E0
void GUI::GUIPaperdoll::SetPortraitExpression(float value)
{
    (*paperCreature.Get()->portraitProperties.GetValueAddress())->expressionTime = value;
    paperCreature.Get()->RenderPortrait();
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

// FUNCTION: 0x007FF570
int GUI::GUIPaperdoll::FindMorphTarget(const ECBase::ECString &name)
{
    unsigned i = 0;
    bool found = false;
    for (;;)
    {
        HeadPreset *a = morphRecipe;
        if (!(i < VolatileWeightSize(a)))
        {
            break;
        }
        HeadPreset::ModelWeight *s = VolatileWeightAt(a, i);
        ECBase::ECString *str =
            reinterpret_cast<ECBase::ECString *>(reinterpret_cast<char *>(s->handle.Get()) + 8);
        if (str->EqualsNoCase(name))
        {
            found = true;
            break;
        }
        ++i;
    }
    if (found)
    {
        return (int)i;
    }
    return -1;
}

// FUNCTION: 0x007FF610
float GUI::GUIPaperdoll::GetMorphTargetWeight(const ECBase::ECString &name)
{
    int idx = FindMorphTarget(name);
    if (idx < 0)
        return 0.0f;
    HeadPreset *h = morphRecipe;
    return h->weights.GetOrDefault((unsigned)idx)->weight;
}

// FUNCTION: 0x007FF680
int GUI::GUIPaperdoll::FindMorphTexture(const ECBase::ECString &part, const ECBase::ECString &parameter)
{
    for (unsigned i = 0; i < morphRecipe->textures.size(); ++i)
    {
        if (morphRecipe->textures[i].part.EqualsNoCase(part) &&
            morphRecipe->textures[i].parameter.EqualsNoCase(parameter))
            return (int)i;
    }
    return -1;
}

// FUNCTION: 0x007FF760
int GUI::GUIPaperdoll::FindMorphMaterialParam(const ECBase::ECString &material, const ECBase::ECString &parameter,
                                              int index)
{
    for (unsigned i = 0; i < morphRecipe->values.size(); ++i)
    {
        if (morphRecipe->values[i].name.EqualsNoCase(material) &&
            morphRecipe->values[i].value.EqualsNoCase(parameter) && morphRecipe->values[i].component == index)
            return (int)i;
    }
    return -1;
}

// FUNCTION: 0x007FF840
int GUI::GUIPaperdoll::FindMorphMaterialVectorParam(const ECBase::ECString &material, const ECBase::ECString &parameter,
                                                    int index)
{
    for (unsigned i = 0; i < morphRecipe->materials.size(); ++i)
    {
        if (morphRecipe->materials[i].material.EqualsNoCase(material) &&
            morphRecipe->materials[i].parameter.EqualsNoCase(parameter) && morphRecipe->materials[i].component == index)
            return (int)i;
    }
    return -1;
}

// FUNCTION: 0x007FF970
int GUI::GUIPaperdoll::GetTattooCount()
{
    return (int)tattoos.size();
}

// FUNCTION: 0x007FFB70
float GUI::GUIPaperdoll::GetListIndex(const ECBase::ECString &name, ECBase::ECDynArray<ECBase::ECString> list)
{
    unsigned int idx = (unsigned int)list.IndexOf(name);
    if (idx == 0xffffffff)
    {
        return 0.0f;
    }
    return (float)idx;
}

static __forceinline unsigned PushBackTexIndex(ECBase::ECDynArray<GUI::HeadPreset::Texture> &v,
                                               const GUI::HeadPreset::Texture &val)
{
    unsigned n = v.InlineSize();
    v.push_back(val);
    return n;
}

// FUNCTION: 0x00802870
void GUI::GUIPaperdoll::SetMorphTexture(const ECBase::ECString &part, const ECBase::ECString &parameter,
                                        const ECBase::ECString &texture)
{
    int idx = FindMorphTexture(part, parameter);
    if (idx < 0)
    {
        HeadPreset::Texture t;
        t.part = part;
        t.parameter = parameter;
        idx = (int)PushBackTexIndex(morphRecipe->textures, t);
    }
    morphRecipe->textures[(unsigned)idx].texture = texture;
}

// FUNCTION: 0x008029A0
void GUI::GUIPaperdoll::SetMorphMaterialFloat(const ECBase::ECString &part, const ECBase::ECString &parameter,
                                              int component, float value)
{
    int idx = FindMorphMaterialParam(part, parameter, component);
    if (idx < 0)
    {
        HeadPreset::MaterialValue mv;
        mv.name = part;
        mv.value = parameter;
        mv.component = component;
        HeadPreset *d = morphRecipe;
        idx = (int)d->values.InlineSize();
        d->values.push_back(mv);
    }
    ECBase::ECDynArray<HeadPreset::MaterialValue> &v = morphRecipe->values;
    HeadPreset::MaterialValue *first = v.RawFirst();
    HeadPreset::MaterialValue *target;
    if (first == 0 || (unsigned)idx >= v.InlineSize())
    {
        target = &ECBase::ECDynArray<HeadPreset::MaterialValue>::s_default;
    }
    else
    {
        target = first + idx;
    }
    target->weight = value;
}

static __forceinline void AddPaperdollCommand(GUI::GUIPaperdoll *pd, GUI::GUIPaperdoll::Command *c)
{
    pd->commands.push_back(c);
}

// FUNCTION: 0x00802BF0
void GUI::GUIPaperdoll::QueueMorphUpdate()
{
    if (flagD8 != 0)
        return;
    CommandCreateMorph *cur = lastMorph;
    if (cur != 0 && !cur->busy && cur->source == sourceCreature)
        return;
    lastMorph = new CommandCreateMorph(creatureRequestId, sourceCreature, this);
    AddPaperdollCommand(this, lastMorph);
    AddPaperdollCommand(this, new CommandApplyMorph(this));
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

// FUNCTION: 0x00803000
void GUI::GUIPaperdoll::CommitHeadMorph()
{
    if (paperCreature.Get() != 0)
    {
        unsigned int i = 0;
        ECBase::ECDynArray<Command *> &arr = commands;
        while (i < CmdSizeBarrier(arr))
        {
            if (!(*CmdAtBarrier(arr, i))->busy)
            {
                (*CmdAtBarrier(arr, i))->Execute();
            }
            (*CmdAtBarrier(arr, i))->Finish();
            i++;
        }
        commands.DeleteAllVirtual(0);
        lastMorph = 0;
        struct MorphData
        {
            Multithreading::SynchSafePointer<GraphicsStructures::Morph> sp;
            void *outData;
            __forceinline MorphData() : sp(0)
            {
            }
        } data;
        Multithreading::SynchSafePointer<GraphicsStructures::Morph> &sp = data.sp;
        CCObject *o = paperCreature.Get();
        void *m = o->CCObject::GetCurrentModel();
        GraphicsStructures::Object *mo = (GraphicsStructures::Object *)(m != 0 ? (char *)m - 8 : 0);
        sp = *mo->GetMorphSafePointer();
        if (sp.target != 0)
        {
            data.outData = 0;
            {
                ECBase::ECString name(L"Head_Morph");
                GraphicsStructures::Morph *morph = sp.Get();
                morph->name = name;
            }
            unsigned int outSize;
            sp.Get()->Write(0x20204350, &data.outData, &outSize);
            SaveGame *save = g_clientExoApp->saveGame;
            Gff4::BlockRef playerChar = save->GetPlayerCharCharStruct();
            Gff4::BlockRef morphBytes;
            if (playerChar.block != 0)
            {
                playerChar.GetStructFieldRef(&morphBytes, 0x4236);
                if (morphBytes.block != 0)
                {
                    morphBytes.ResizeList(outSize);
                    unsigned int k = 0;
                    if (outSize > 0)
                    {
                        do
                        {
                            morphBytes.SetListUInt8(k, static_cast<unsigned char *>(data.outData) + k);
                            k++;
                        } while (k < outSize);
                    }
                }
            }
            if (sourceCreature != 0)
            {
                GameModeController *gmc = g_clientExoApp->gameModeController;
                if (gmc->GetGameMode() == 0xb)
                {
                    CCCreature *creature = sourceCreature;
                    creature->modelBuildAllowed = true;
                }
                __declspec(align(16)) CAppearance app;
                CAppearance *source = sourceCreature->appearance;
                app.CopyFrom(source);
                AnimBase *p = GetCreatureAnimBarrier(sourceCreature);
                p->RemoveAllTrees();
                sourceCreature->appearance->SizeFromAprBase(0);
                sourceCreature->SetAppearance(&app, false, false, false);
            }
        }
    }
}

// FUNCTION: 0x00803300
void GUI::GUIPaperdoll::SetMouthHeight(float value)
{
    SliderWeightFromValue(0, &value, false, true);
    mouthHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803330
void GUI::GUIPaperdoll::SetLipSize(float value)
{
    SliderWeightFromValue(1, &value, false, true);
    lipSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803360
void GUI::GUIPaperdoll::SetMouthWidth(float value)
{
    SliderWeightFromValue(2, &value, false, true);
    mouthWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803390
void GUI::GUIPaperdoll::SetOverbiteUnderbite(float value)
{
    SliderWeightFromValue(3, &value, false, true);
    overbiteUnderbite = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008033C0
void GUI::GUIPaperdoll::SetEyeSpacing(float value)
{
    SliderWeightFromValue(4, &value, false, true);
    eyeSpacing = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008033F0
void GUI::GUIPaperdoll::SetEyeHeight(float value)
{
    SliderWeightFromValue(5, &value, false, true);
    eyeHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803420
void GUI::GUIPaperdoll::SetEyeSize(float value)
{
    SliderWeightFromValue(6, &value, false, true);
    eyeSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803450
void GUI::GUIPaperdoll::SetEyeShadowIntensity(float value)
{
    ECBase::ECDynArray<ECBase::ECString> *arr = &morphRecipe->names2;
    eyeShadowIntensity = value;
    if ((*arr)[4].size())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 1, eyeShadowIntensity);
        QueueMorphUpdate();
    }
}

// FUNCTION: 0x00803550
void GUI::GUIPaperdoll::SetEyeShape(float value)
{
    eyeShape = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803570
void GUI::GUIPaperdoll::SetCheekboneDepth(float value)
{
    SliderWeightFromValue(0xb, &value, false, true);
    cheekboneDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008035A0
void GUI::GUIPaperdoll::SetCheekboneWidth(float value)
{
    SliderWeightFromValue(0xc, &value, false, true);
    cheekboneWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008035D0
void GUI::GUIPaperdoll::SetCheekShallowFull(float value)
{
    SliderWeightFromValue(0xd, &value, true, true);
    cheekShallowFull = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803600
void GUI::GUIPaperdoll::SetCheekboneHeight(float value)
{
    SliderWeightFromValue(0xe, &value, false, true);
    cheekboneHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803630
void GUI::GUIPaperdoll::SetCheekWidth(float value)
{
    SliderWeightFromValue(0xf, &value, false, true);
    cheekWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803660
void GUI::GUIPaperdoll::SetBrowDepth(float value)
{
    SliderWeightFromValue(0x10, &value, false, true);
    browDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803690
void GUI::GUIPaperdoll::SetBrowHeight(float value)
{
    SliderWeightFromValue(0x11, &value, false, true);
    browHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008036C0
void GUI::GUIPaperdoll::SetChinHeight(float value)
{
    SliderWeightFromValue(0x12, &value, false, true);
    chinHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008036F0
void GUI::GUIPaperdoll::SetChinDepth(float value)
{
    SliderWeightFromValue(0x13, &value, false, true);
    chinDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803720
void GUI::GUIPaperdoll::SetChinWidth(float value)
{
    SliderWeightFromValue(0x14, &value, false, true);
    chinWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803750
void GUI::GUIPaperdoll::SetJawWidth(float value)
{
    SliderWeightFromValue(0x15, &value, false, true);
    jawWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803780
void GUI::GUIPaperdoll::SetBridgeDepth(float value)
{
    SliderWeightFromValue(0x16, &value, false, true);
    bridgeDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008037B0
void GUI::GUIPaperdoll::SetBridgeWidth(float value)
{
    SliderWeightFromValue(0x17, &value, false, true);
    bridgeWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008037E0
void GUI::GUIPaperdoll::SetNoseHeight(float value)
{
    SliderWeightFromValue(0x18, &value, false, true);
    noseHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803810
void GUI::GUIPaperdoll::SetNoseDepth(float value)
{
    SliderWeightFromValue(0x19, &value, false, true);
    noseDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803840
void GUI::GUIPaperdoll::SetTipWidth(float value)
{
    SliderWeightFromValue(0x1a, &value, false, true);
    tipWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803870
void GUI::GUIPaperdoll::SetNoseSize(float value)
{
    SliderWeightFromValue(0x1b, &value, false, true);
    noseSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008038A0
void GUI::GUIPaperdoll::SetTipDepth(float value)
{
    SliderWeightFromValue(0x1c, &value, false, true);
    tipDepth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x008038D0
void GUI::GUIPaperdoll::SetNostrilWidth(float value)
{
    SliderWeightFromValue(0x1d, &value, false, true);
    nostrilWidth = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803900
void GUI::GUIPaperdoll::SetNoseShape(float value)
{
    noseShape = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803920
void GUI::GUIPaperdoll::SetEarHeight(float value)
{
    SliderWeightFromValue(0x1f, &value, false, true);
    earHeight = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803950
void GUI::GUIPaperdoll::SetEarSize(float value)
{
    SliderWeightFromValue(0x20, &value, false, false);
    earSize = value;
    QueueMorphUpdate();
}

// FUNCTION: 0x00803980
void GUI::GUIPaperdoll::SetNeckThickness(float value)
{
    SliderWeightFromValue(0x21, &value, false, true);
    neckThickness = value;
    QueueMorphUpdate();
}

static __forceinline void SetTattooOpacity(GUI::GUIPaperdoll *doll, const ECBase::ECString &part,
                                           const ECBase::ECString &parameter, int component)
{
    doll->SetMorphMaterialFloat(part, parameter, component, doll->tattooIntensity);
}

// FUNCTION: 0x008039B0
void GUI::GUIPaperdoll::SetTattoo(float value)
{
    if (value == 0.0f)
        attr154.Set(false);
    else
        attr154.Set(true);
    if (tattoos.size() == 0)
    {
        tattoo = value;
    }
    else
    {
        int component = tattoos[(unsigned)tattoo].component;
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTattooParameters", component, 0.0f);
        tattoo = value;
        TattooEntry &entry = tattoos[(unsigned)tattoo];
        SetMorphTexture(L"FaceM1", L"mml_tTattooMask", entry.name);
        int component2 = tattoos[(unsigned)tattoo].component;
        if (entry.name.size() > 0)
        {
            SetTattooOpacity(this, L"FaceM1", L"mml_vTattooParameters", component2);
        }
        QueueMorphUpdate();
    }
}

// FUNCTION: 0x00803C80
void GUI::GUIPaperdoll::SetTattooIntensity(float value)
{
    tattooIntensity = value;
    float minV = 0.000001f;
    if (!(tattoo < minV))
    {
        if (tattoos.size() != 0)
        {
            int comp = tattoos[(unsigned)tattoo].component;
            SetMorphMaterialFloat(L"FaceM1", L"mml_vTattooParameters", comp, tattooIntensity);
            QueueMorphUpdate();
        }
    }
}

// FUNCTION: 0x00803DC0
void GUI::GUIPaperdoll::SetEyebrows(float value)
{
    if (eyebrows >= 0.0f)
    {
        SetEyebrowWeight(this, L"FaceM1", L"g_vFacialHairWeights", 0.0f);
    }
    eyebrows = value;
    if (value >= 0.0f)
    {
        SetEyebrowWeight(this, L"FaceM1", L"g_vFacialHairWeights", 1.0f);
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x00803F60
void GUI::GUIPaperdoll::SetStubble(float value)
{
    stubble = value;
    unsigned int bits = (unsigned int)value;
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (bits & (1 << i))
        {
            SetMorphMaterialFloat(L"FaceM1", L"g_vFacialHairWeights", (int)(i + 4), 1.0f);
        }
        else
        {
            SetMorphMaterialFloat(L"FaceM1", L"g_vFacialHairWeights", (int)(i + 4), 0.0f);
        }
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x008040D0
void GUI::GUIPaperdoll::SetBlushIntensity(float value)
{
    ECBase::ECDynArray<ECBase::ECString> *arr = &morphRecipe->names2;
    blushIntensity = value;
    if ((*arr)[5].size())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 2, blushIntensity);
        QueueMorphUpdate();
    }
}

// FUNCTION: 0x008041D0
void GUI::GUIPaperdoll::SetLipIntensity(float value)
{
    ECBase::ECDynArray<ECBase::ECString> *arr = &morphRecipe->names2;
    lipIntensity = value;
    if ((*arr)[1].size())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 0, lipIntensity);
        QueueMorphUpdate();
    }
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

// FUNCTION: 0x00804390
void GUI::GUIPaperdoll::BuildTattooList(std::vector<TattooEntry> *list)
{
    list->resize(0);
    list->push_back(TattooEntry(L"", 0));
    if (sourceCreature)
    {
        int background = sourceCreature->stats.Get()->GetBackground();
        int race = sourceCreature->GetRacialType();
        if (race == 3 || (race == 2 && background != 1))
        {
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 0));
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 1));
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 2));
            list->push_back(TattooEntry(L"UH_PCT_H01_0T", 3));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 0));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 1));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 2));
            list->push_back(TattooEntry(L"UH_PCT_H02_0T", 3));
        }
        if (race == 2 && (background == 1 || background == 6))
        {
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 3));
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED1_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED2_0T", 3));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED3_0T", 3));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 0));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 1));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 2));
            list->push_back(TattooEntry(L"UH_TAT_ED4_0T", 3));
        }
        if (race == 1)
        {
            if (background == 5 || background == 6)
            {
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 0));
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 1));
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 2));
                list->push_back(TattooEntry(L"UH_PCT_DN1_0T", 3));
            }
            if (background == 2 || background == 6)
            {
                list->push_back(TattooEntry(L"UH_PMT_001_0T", 3));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 0));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 1));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 2));
                list->push_back(TattooEntry(L"UH_PCT_DC1_0T", 3));
            }
        }
    }
    if (list->size() == 1)
    {
        for (unsigned i = 0; i < ConfigTattooCount(CharGenMorphConfig::Get()); ++i)
        {
            for (unsigned j = 0; j < 4; ++j)
                list->push_back(FUN_007FEC70(ConfigTattooAt(CharGenMorphConfig::Get(), i), j));
        }
    }
}

// FUNCTION: 0x00804C60
void GUI::GUIPaperdoll::SetEyeColor(float value)
{
    eyeColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)eyeColor;
    ECBase::ECString &src = DynStrAtVolatile(cfg->eyeColors, idx);
    ECBase::ECString &dst = DynStrAtVolatile(morphRecipe->names2, 2);
    dst = src;
    QueueMorphUpdate();
}

// FUNCTION: 0x00804D40
void GUI::GUIPaperdoll::SetEyeShadowColor(float value)
{
    eyeShadowColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)eyeShadowColor;
    morphRecipe->names2[4] = cfg->eyeShadowColors[idx];
    if (!morphRecipe->names2[4].empty())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 1, eyeShadowIntensity);
    }
    else
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 1, 0.0f);
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x00804F60
void GUI::GUIPaperdoll::SetTattooColor(float value)
{
    tattooColor = value;
    unsigned idx = (unsigned)(int)value;
    char *__restrict palette = reinterpret_cast<char *>(CharGenMorphConfig::Get());
    palette += offsetof(CharGenMorphConfig, tattooColors);
    DynStrAtVolatile(morphRecipe->names2, 6) =
        DynStrAtVolatile(*reinterpret_cast<ECBase::ECDynArray<ECBase::ECString> *>(palette), idx);
    DynStrAtVolatile(morphRecipe->names2, 7) = DynStrAtVolatile(CharGenMorphConfig::Get()->tattooColors, idx);
    DynStrAtVolatile(morphRecipe->names2, 8) = DynStrAtVolatile(CharGenMorphConfig::Get()->tattooColors, idx);
    DynStrAtVolatile(morphRecipe->names2, 9) = DynStrAtVolatile(CharGenMorphConfig::Get()->tattooColors, idx);
    QueueMorphUpdate();
}

// FUNCTION: 0x008051E0
void GUI::GUIPaperdoll::SetEyebrowColor(float value)
{
    eyebrowColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)eyebrowColor;
    ECBase::ECString &src = DynStrAtVolatile(cfg->eyebrowColors, idx);
    ECBase::ECString &dst = DynStrAtVolatile(morphRecipe->names2, 10);
    dst = src;
    QueueMorphUpdate();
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

// FUNCTION: 0x008052C0
void GUI::GUIPaperdoll::SetHair(float value)
{
    unsigned int index = (int)hair;
    if (HairComponent(this, index) > 0)
        ApplyHairWeight(this, index, 0.0f, L"HairM1", L"g_vFacialHairWeights");

    hair = value;
    index = (int)value;
    int race = GetHeroRaceGenderIndex();
    CharGenMorphConfig *config = CharGenMorphConfig::Get();
    ECBase::ECString &name = config->list70[race][index];
    morphRecipe->names[2] = name;

    if (HairComponent(this, index) > 0)
        ApplyHairWeight(this, index, 1.0f, L"HairM1", L"g_vFacialHairWeights");
    QueueMorphUpdate();
}

static __forceinline unsigned int FloatToUInt(float f)
{
    return (unsigned int)f;
}

// FUNCTION: 0x008055C0
void GUI::GUIPaperdoll::SetBeard(float value)
{
    beard = value;
    unsigned int idx = FloatToUInt(beard);
    int hr = GetHeroRaceGenderIndex();
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    if (cfg->beards[hr].Count() != 0)
    {
        hr = GetHeroRaceGenderIndex();
        cfg = CharGenMorphConfig::Get();
        *reinterpret_cast<ECBase::ECString *>(morphRecipe->names.At(3)) =
            *reinterpret_cast<ECBase::ECString *>(cfg->beards[hr].At(idx));
        QueueMorphUpdate();
        return;
    }
    reinterpret_cast<ECBase::ECString *>(morphRecipe->names.At(3))->Assign(L"");
    QueueMorphUpdate();
}

// FUNCTION: 0x008056A0
void GUI::GUIPaperdoll::SetHairColor(float value)
{
    hairColor = value;
    unsigned index = static_cast<unsigned>(value);
    char *__restrict palette = reinterpret_cast<char *>(CharGenMorphConfig::Get());
    palette += offsetof(CharGenMorphConfig, hairColors);
    DynStrAtVolatile(morphRecipe->names2, 3) =
        DynStrAtVolatile(*reinterpret_cast<ECBase::ECDynArray<ECBase::ECString> *>(palette), index);
    DynStrAtVolatile(morphRecipe->names2, 11) = DynStrAtVolatile(CharGenMorphConfig::Get()->beardColors, index);
    QueueMorphUpdate();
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

// FUNCTION: 0x00805800
void GUI::GUIPaperdoll::SetSkinComplexion(float value)
{
    skinComplexion = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned int idx = (unsigned int)skinComplexion;
    ECBase::ECString copy(cfg->skinComplexions[idx]);
    {
        SetMorphTexture(SkinString(L"FaceM1"), SkinString(L"mml_tDiffuse"), copy);
    }
    if (copy.size() > 0)
    {
        SkinCharacter(copy, (unsigned)copy.size() - 1) = L'n';
        SetMorphTexture(SkinString(L"FaceM1"), SkinString(L"mml_tNormalMap"), copy);
    }
    QueueMorphUpdate();
}

// FUNCTION: 0x00805A00
void GUI::GUIPaperdoll::SetSkinTone(float value)
{
    skinTone = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)skinTone;
    ECBase::ECString *src;
    if (idx < cfg->skinTones.InlineSize())
        src = &cfg->skinTones.RawFirst()[idx];
    else
        src = &ECBase::ECDynArray<ECBase::ECString>::s_default;

    ECBase::ECDynArray<ECBase::ECString> *arr = &morphRecipe->names2;
    ECBase::ECString *dst;
    if (!arr->empty())
        dst = &arr->CheckedAt(0);
    else
        dst = &ECBase::ECDynArray<ECBase::ECString>::s_default;

    *dst = *src;
    QueueMorphUpdate();
}

// FUNCTION: 0x00805AE0
void GUI::GUIPaperdoll::SetBlushColor(float value)
{
    blushColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)blushColor;
    morphRecipe->names2[5] = cfg->blushColors[idx];
    if (morphRecipe->names2[5].size())
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 2, blushIntensity);
    }
    else
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 2, 0.0f);
    }
    QueueMorphUpdate();
}

static __forceinline void SetLipTint(GUI::GUIPaperdoll *doll, const ECBase::ECString &part,
                                     const ECBase::ECString &parameter)
{
    doll->SetMorphMaterialFloat(part, parameter, 0, doll->lipIntensity);
}

// FUNCTION: 0x00805D00
void GUI::GUIPaperdoll::SetLipColor(float value)
{
    lipColor = value;
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    unsigned idx = (unsigned)lipColor;
    morphRecipe->names2[1] = cfg->lipColors[idx];
    if (morphRecipe->names2[1].size())
    {
        SetLipTint(this, L"FaceM1", L"mml_vTintMaskColours");
    }
    else
    {
        SetMorphMaterialFloat(L"FaceM1", L"mml_vTintMaskColours", 0, 0.0f);
    }
    QueueMorphUpdate();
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

// FUNCTION: 0x00805F20
void GUI::GUIPaperdoll::ReadSlidersFromRecipe()
{
    if (!morphRecipe)
    {
        return;
    }

    mouthHeight = -GetMorphTargetWeight(L"UH_MTH_05a_0") + GetMorphTargetWeight(L"UH_MTH_14a_0");
    lipSize = GetMorphTargetWeight(L"UH_MTH_07a_0") - GetMorphTargetWeight(L"UH_MTH_08a_0");
    mouthWidth = -GetMorphTargetWeight(L"UH_MTH_11a_0") + GetMorphTargetWeight(L"UH_MTH_17a_0");
    overbiteUnderbite = -GetMorphTargetWeight(L"UH_MTH_12a_0") + GetMorphTargetWeight(L"UH_MTH_13a_0");

    eyeSpacing = -GetMorphTargetWeight(L"UHM_EYE_03a_0") + GetMorphTargetWeight(L"UHM_EYE_08a_0");
    eyeHeight = -GetMorphTargetWeight(L"UHM_EYE_19a_0") + GetMorphTargetWeight(L"UHM_EYE_20a_0");
    eyeSize = -GetMorphTargetWeight(L"UHM_EYE_09a_0") + GetMorphTargetWeight(L"UHM_EYE_06a_0");

    eyeColor =
        GetListIndex(*static_cast<ECBase::ECString *>(morphRecipe->names2.At(2)), CharGenMorphConfig::Get()->eyeColors);
    eyeShadowColor = GetListIndex(*static_cast<ECBase::ECString *>(morphRecipe->names2.At(4)),
                                  CharGenMorphConfig::Get()->eyeShadowColors);
    eyeShadowIntensity = 1.0f;
    int index = FindMorphMaterialParam(L"FaceM1", L"mml_vTintMaskColours", 1);
    if (index >= 0)
    {
        eyeShadowIntensity = morphRecipe->values[index].weight;
    }

    eyeShape = 0.0f;
    ECBase::ECString eyeTarget;
    ECBase::ECString eyeLashes;
    unsigned int i = 0;
    unsigned int eyeCount = GetEyeShapeCount();
    for (; i < eyeCount; ++i)
    {
        float shapeWeight;
        GetEyeShapeTargets(i, &eyeTarget, &eyeLashes, &shapeWeight);
        if (GetMorphTargetWeight(eyeTarget) > 0.001f)
        {
            eyeShape = (float)(i + 1);
            break;
        }
    }

    cheekboneDepth = -GetMorphTargetWeight(L"UH_CHK_01a_0") + GetMorphTargetWeight(L"UH_CHK_06a_0");
    cheekboneWidth = -GetMorphTargetWeight(L"UH_CHK_02a_0") + GetMorphTargetWeight(L"UH_CHK_03a_0");
    cheekShallowFull = GetMorphTargetWeight(L"UH_CHK_07a_0");
    cheekboneHeight = GetMorphTargetWeight(L"UH_CHK_08a_0") - GetMorphTargetWeight(L"UH_CHK_13a_0");
    cheekWidth = GetMorphTargetWeight(L"UH_CHK_04a_0");

    browDepth = GetMorphTargetWeight(L"UH_BRW_01a_0") - GetMorphTargetWeight(L"UH_BRW_02a_0");
    browHeight = GetMorphTargetWeight(L"UH_BRW_04a_0") - GetMorphTargetWeight(L"UH_BRW_05a_0");

    chinHeight = -GetMorphTargetWeight(L"UH_JAW_02a_0") + GetMorphTargetWeight(L"UH_JAW_06a_0");
    chinDepth = -GetMorphTargetWeight(L"UH_JAW_03a_0") + GetMorphTargetWeight(L"UH_JAW_04a_0");
    chinWidth = -GetMorphTargetWeight(L"UH_JAW_05a_0") + GetMorphTargetWeight(L"UH_JAW_07a_0");
    jawWidth = -GetMorphTargetWeight(L"UH_JAW_09a_0") + GetMorphTargetWeight(L"UH_JAW_10a_0");

    bridgeDepth = -GetMorphTargetWeight(L"UH_NOS_07a_0") + GetMorphTargetWeight(L"UH_NOS_08a_0");
    bridgeWidth = -GetMorphTargetWeight(L"UH_NOS_09a_0") + GetMorphTargetWeight(L"UH_NOS_10a_0");
    noseHeight = -GetMorphTargetWeight(L"UH_NOS_11a_0") + GetMorphTargetWeight(L"UH_NOS_18a_0");
    noseDepth = GetMorphTargetWeight(L"UH_NOS_35a_0") - GetMorphTargetWeight(L"UH_NOS_36a_0");
    tipWidth = -GetMorphTargetWeight(L"UH_NOS_13a_0") + GetMorphTargetWeight(L"UH_NOS_15a_0");
    noseSize = -GetMorphTargetWeight(L"UH_NOS_33a_0") + GetMorphTargetWeight(L"UH_NOS_34a_0");
    tipDepth = GetMorphTargetWeight(L"UH_NOS_37a_0") - GetMorphTargetWeight(L"UH_NOS_38a_0");
    nostrilWidth = GetMorphTargetWeight(L"UH_NOS_01a_0") - GetMorphTargetWeight(L"UH_NOS_02a_0");

    noseShape = 0.0f;
    ECBase::ECString noseName;
    for (i = 0; i < (unsigned int)GetNoseShapeCount(); ++i)
    {
        float shapeWeight;
        GetNoseShapeTarget(i, &noseName, &shapeWeight);
        if (GetMorphTargetWeight(noseName) > 0.001f)
        {
            noseShape = (float)(i + 1);
            break;
        }
    }

    earHeight = -GetMorphTargetWeight(L"UH_EAR_01a_0") + GetMorphTargetWeight(L"UH_EAR_06a_0");
    earSize = GetMorphTargetWeight(L"UH_EAR_03a_0") - GetMorphTargetWeight(L"UH_EAR_05a_0");
    neckThickness = -GetMorphTargetWeight(L"UH_NEC_02a_0") + GetMorphTargetWeight(L"UH_NEC_03a_0");

    tattoo = 0.0f;
    int tattooChannel = 0;
    index = FindMorphTexture(L"FaceM1", L"mml_tTattooMask");
    if (index >= 0)
    {
        for (i = 0; i < 4; ++i)
        {
            int materialIndex = FindMorphMaterialParam(L"FaceM1", L"mml_vTattooParameters", i);
            if (materialIndex >= 0 && morphRecipe->values[materialIndex].weight > 1e-6f)
            {
                tattooChannel = i;
                break;
            }
        }
        for (unsigned int j = 0; j < tattoos.InlineSize(); ++j)
        {
            if (morphRecipe->textures[index].texture == tattoos[j].name && tattooChannel == tattoos[j].component)
            {
                tattoo = (float)j;
            }
        }
    }

    tattooColor = GetListIndex(morphRecipe->names2[6], CharGenMorphConfig::Get()->tattooColors);
    tattooIntensity = 1.0f;
    index = FindMorphMaterialParam(L"FaceM1", L"mml_vTattooParameters", tattooChannel);
    if (index >= 0)
    {
        tattooIntensity = morphRecipe->values[index].weight;
    }

    eyebrows = -1.0f;
    for (unsigned int k = 0; k < 4; ++k)
    {
        index = FindMorphMaterialParam(L"FaceM1", L"g_vFacialHairWeights", k);
        if (index >= 0 && morphRecipe->values[index].weight > 1e-6f)
        {
            eyebrows = (float)k;
            break;
        }
    }

    unsigned int stubbleMask = 0;
    for (unsigned int s = 0; s < 4; ++s)
    {
        index = FindMorphMaterialParam(L"FaceM1", L"g_vFacialHairWeights", s + 4);
        if (index >= 0)
        {
            if (morphRecipe->values[index].weight > 1e-6f)
            {
                stubbleMask |= (1u << s);
            }
        }
    }
    stubble = (float)stubbleMask;

    eyebrowColor = GetListIndex(morphRecipe->names2[10], CharGenMorphConfig::Get()->eyebrowColors);

    unsigned int hairComponent = 0;
    for (unsigned int k = 0; k < 4; ++k)
    {
        index = FindMorphMaterialParam(L"HairM1", L"g_vFacialHairWeights", k + 4);
        if (index >= 0 && morphRecipe->values[index].weight > 0.0f)
        {
            hairComponent = k + 1;
            break;
        }
    }

    for (i = 0; i < GetHairModels(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex()).InlineSize(); ++i)
    {
        if (GetHairModels(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex())[i] == morphRecipe->names[2] &&
            GetHairSubIndices(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex())[i] == hairComponent)
        {
            hair = (float)i;
            break;
        }
    }

    beard = GetListIndex(morphRecipe->names[3], GetBeards(CharGenMorphConfig::Get(), GetHeroRaceGenderIndex()));
    hairColor = GetListIndex(morphRecipe->names2[3], CharGenMorphConfig::Get()->hairColors);

    skinComplexion = 0.0f;
    index = FindMorphTexture(L"FaceM1", L"mml_tDiffuse");
    if (index >= 0)
    {
        skinComplexion = GetListIndex(morphRecipe->textures[index].texture, CharGenMorphConfig::Get()->skinComplexions);
    }

    skinTone = GetListIndex(morphRecipe->names2[0], CharGenMorphConfig::Get()->skinTones);
    blushColor = GetListIndex(morphRecipe->names2[5], CharGenMorphConfig::Get()->skinTones);
    blushIntensity = 1.0f;
    index = FindMorphMaterialParam(L"FaceM1", L"mml_vTintMaskColours", 2);
    if (index >= 0)
    {
        blushIntensity = morphRecipe->values[index].weight;
    }

    lipColor = GetListIndex(morphRecipe->names2[1], CharGenMorphConfig::Get()->lipColors);
    lipIntensity = 1.0f;
    index = FindMorphMaterialParam(L"FaceM1", L"mml_vTintMaskColours", 0);
    if (index >= 0)
    {
        lipIntensity = morphRecipe->values[index].weight;
    }
}

// FUNCTION: 0x00807D10
void GUI::GUIPaperdoll::SetMorphTargetWeight(const ECBase::ECString &name, float weight, bool add)
{
    if (!name.empty())
    {
        int index = FindMorphTarget(name);
        if (index < 0)
        {
            struct ScopedModelWeight
            {
                Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> handle;
                float weight;
                __forceinline ScopedModelWeight() : handle(0), weight(0.0f)
                {
                }
            } mw;
            mw.handle = GraphicsStructures::GraphicsStructuresManager::Get()->FindObjectBlueprint((void *)&name);
            if (!mw.handle.target)
            {
                mw.handle = GraphicsStructures::GraphicsStructuresManager::Get()->LoadObjectBlueprint((void *)&name);
                if (!mw.handle.target)
                    return;
            }
            HeadPreset *data = morphRecipe;
            index = (int)data->weights.InlineSize();
            data->weights.push_back(*reinterpret_cast<const HeadPreset::ModelWeight *>(&mw));
        }
        HeadPreset::ModelWeight *p =
            reinterpret_cast<HeadPreset::ModelWeight *>(morphRecipe->weights.At((unsigned)index));
        if (add)
        {
            p = (HeadPreset::ModelWeight *)&p->weight;
            *(float *)p += weight;
        }
        else
        {
            p->weight = weight;
        }
        HeadPreset::ModelWeight *q = morphRecipe->weights.GetOrDefault((unsigned)index);
        if (q->weight > -0.0010000000474974513f)
        {
            HeadPreset::ModelWeight *r =
                reinterpret_cast<HeadPreset::ModelWeight *>(morphRecipe->weights.At((unsigned)index));
            if (r->weight < 0.0010000000474974513f)
            {
                morphRecipe->weights.FUN_00807AE0((unsigned)index);
            }
        }
    }
}

static __forceinline void CopyTargetWeight(GUI::GUIPaperdoll *doll, const ECBase::ECString &target,
                                           const ECBase::ECString &name)
{
    doll->SetMorphTargetWeight(target, doll->GetMorphTargetWeight(name), true);
}

// FUNCTION: 0x00807F10
void GUI::GUIPaperdoll::SetSliderTargetWeight(const ECBase::ECString &name, float value, bool positive_side, int mesh,
                                              bool keep)
{
    if (positive_side)
    {
        if (value < 0.0f)
        {
            value = 0.0f;
        }
    }
    else if (value > 0.0f)
    {
        value = 0.0f;
    }
    else
    {
        value = -value;
    }

    const wchar_t *s;
    switch (mesh)
    {
    case 1:
        s = L"UH_UEM_BASa_0";
        break;
    case 2:
        s = L"UH_ULM_BASa_0";
        break;
    default:
        s = L"UH_UHM_BASa_0";
        break;
    }

    if (!keep)
    {
        CopyTargetWeight(this, s, name);
    }

    SetMorphTargetWeight(s, -value, true);
    SetMorphTargetWeight(name, value, false);
}

// FUNCTION: 0x00808040
void GUI::GUIPaperdoll::ResetMorphEditor()
{
    if (morphRecipe)
    {
        delete morphRecipe;
    }
    morphRecipe = new HeadPreset();
    morphRecipe->names.resize(6);
    morphRecipe->names2.resize(12);
    memset(&mouthHeight, 0, 200);
    eyeShadowIntensity = 1.0f;
    blushIntensity = 1.0f;
    lipIntensity = 1.0f;
    tattooIntensity = 1.0f;
    flagD8 = 1;
    eyebrows = -1.0f;
    eyebrowColor = -1.0f;
    SetTattooColor(0.0f);
    flagD8 = 0;
    SetMorphTargetWeight(L"UH_UEM_BASa_0", 0.0f, true);
    SetMorphTargetWeight(L"UH_ULM_BASa_0", 0.0f, true);
    SetMorphTargetWeight(L"UH_UHM_BASa_0", 0.0f, true);
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 1, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 2, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 3, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"mml_vTattooParameters", 4, Math::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f));
    SetMorphMaterialVector(L"FaceM1", L"g_vFacialHairColour", 0, Math::VectorUA4f(0.08f, 0.04f, 0.05f, 1.0f));
    SetMorphMaterialFloat(L"FaceM1", L"g_vFacialHairWeights", 4, 0.0f);
}

// FUNCTION: 0x00808510
void GUI::GUIPaperdoll::ApplySliderValues(void *values, bool keep)
{
    if (keep)
    {
        static_cast<std::vector<HeadPreset::ModelWeight> &>(morphRecipe->weights) =
            static_cast<const std::vector<HeadPreset::ModelWeight> &>(vec1E8);
    }

    const float *sliders = static_cast<const float *>(values);

    SetSliderTargetWeight(L"UH_MTH_05a_0", sliders[0], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_14a_0", sliders[0], true, 0, keep);

    SetSliderTargetWeight(L"UH_MTH_08a_0", sliders[1], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_07a_0", sliders[1], true, 0, keep);

    SetSliderTargetWeight(L"UH_MTH_11a_0", sliders[2], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_17a_0", sliders[2], true, 0, keep);

    SetSliderTargetWeight(L"UH_MTH_12a_0", sliders[3], false, 0, keep);
    SetSliderTargetWeight(L"UH_MTH_13a_0", sliders[3], true, 0, keep);

    SetSliderTargetWeight(L"UHM_EYE_03a_0", sliders[4], false, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_03a_0", sliders[4], false, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_03a_0", sliders[4], false, 2, keep);
    SetSliderTargetWeight(L"UHM_EYE_08a_0", sliders[4], true, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_08a_0", sliders[4], true, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_08a_0", sliders[4], true, 2, keep);

    SetSliderTargetWeight(L"UHM_EYE_19a_0", sliders[5], false, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_19a_0", sliders[5], false, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_19a_0", sliders[5], false, 2, keep);
    SetSliderTargetWeight(L"UHM_EYE_20a_0", sliders[5], true, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_20a_0", sliders[5], true, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_20a_0", sliders[5], true, 2, keep);

    SetSliderTargetWeight(L"UHM_EYE_09a_0", sliders[6], false, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_09a_0", sliders[6], false, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_09a_0", sliders[6], false, 2, keep);
    SetSliderTargetWeight(L"UHM_EYE_06a_0", sliders[6], true, 0, keep);
    SetSliderTargetWeight(L"UEM_EYE_06a_0", sliders[6], true, 1, keep);
    SetSliderTargetWeight(L"ULM_EYE_06a_0", sliders[6], true, 2, keep);

    unsigned int eyeIndex = 0;
    unsigned int eyeCount = GetEyeShapeCount();
    for (; eyeIndex < eyeCount; ++eyeIndex)
    {
        ECBase::ECString face;
        ECBase::ECString lashes;
        float weight;
        GetEyeShapeTargets(eyeIndex, &face, &lashes, &weight);
        SetSliderTargetWeight(face, 0.0f, true, 0, false);
        SetSliderTargetWeight(lashes, 0.0f, true, 2, false);
    }

    unsigned int selectedEye = static_cast<unsigned int>(eyeShape);
    if (selectedEye > 0)
    {
        ECBase::ECString face;
        ECBase::ECString lashes;
        float weight = 0.0f;
        GetEyeShapeTargets(selectedEye - 1, &face, &lashes, &weight);
        SetSliderTargetWeight(face, weight, true, 0, keep);
        SetSliderTargetWeight(lashes, weight, true, 2, keep);
    }

    SetSliderTargetWeight(L"UH_CHK_01a_0", sliders[11], false, 0, keep);
    SetSliderTargetWeight(L"UH_CHK_06a_0", sliders[11], true, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_02a_0", sliders[12], false, 0, keep);
    SetSliderTargetWeight(L"UH_CHK_03a_0", sliders[12], true, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_07a_0", sliders[13], true, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_08a_0", sliders[14], true, 0, keep);
    SetSliderTargetWeight(L"UH_CHK_13a_0", sliders[14], false, 0, keep);

    SetSliderTargetWeight(L"UH_CHK_04a_0", sliders[15], true, 0, keep);

    SetSliderTargetWeight(L"UH_BRW_01a_0", sliders[16], true, 0, keep);
    SetSliderTargetWeight(L"UH_BRW_02a_0", sliders[16], false, 0, keep);

    SetSliderTargetWeight(L"UH_BRW_04a_0", sliders[17], true, 0, keep);
    SetSliderTargetWeight(L"UH_BRW_05a_0", sliders[17], false, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_02a_0", sliders[18], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_06a_0", sliders[18], true, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_03a_0", sliders[19], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_04a_0", sliders[19], true, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_05a_0", sliders[20], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_07a_0", sliders[20], true, 0, keep);

    SetSliderTargetWeight(L"UH_JAW_09a_0", sliders[21], false, 0, keep);
    SetSliderTargetWeight(L"UH_JAW_10a_0", sliders[21], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_07a_0", sliders[22], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_08a_0", sliders[22], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_09a_0", sliders[23], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_10a_0", sliders[23], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_11a_0", sliders[24], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_18a_0", sliders[24], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_35a_0", sliders[25], true, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_36a_0", sliders[25], false, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_13a_0", sliders[26], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_15a_0", sliders[26], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_33a_0", sliders[27], false, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_34a_0", sliders[27], true, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_37a_0", sliders[28], true, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_38a_0", sliders[28], false, 0, keep);

    SetSliderTargetWeight(L"UH_NOS_01a_0", sliders[29], true, 0, keep);
    SetSliderTargetWeight(L"UH_NOS_02a_0", sliders[29], false, 0, keep);

    for (unsigned int i = 0; i < static_cast<unsigned int>(GetNoseShapeCount()); ++i)
    {
        ECBase::ECString name;
        float weight;
        GetNoseShapeTarget(i, &name, &weight);
        SetSliderTargetWeight(name, 0.0f, true, 0, false);
    }

    unsigned int selectedNose = static_cast<unsigned int>(noseShape);
    if (selectedNose > 0)
    {
        ECBase::ECString name;
        float weight = 0.0f;
        GetNoseShapeTarget(selectedNose - 1, &name, &weight);
        SetSliderTargetWeight(name, weight, true, 0, keep);
    }

    SetSliderTargetWeight(L"UH_EAR_01a_0", sliders[31], false, 0, keep);
    SetSliderTargetWeight(L"UH_EAR_06a_0", sliders[31], true, 0, keep);

    SetSliderTargetWeight(L"UH_EAR_03a_0", sliders[32], true, 0, keep);
    SetSliderTargetWeight(L"UH_EAR_05a_0", sliders[32], false, 0, keep);

    SetSliderTargetWeight(L"UH_NEC_02a_0", sliders[33], false, 0, keep);
    SetSliderTargetWeight(L"UH_NEC_03a_0", sliders[33], true, 0, keep);
}

// FUNCTION: 0x00809980
void GUI::GUIPaperdoll::BuildMorphRecipe(HeadPreset *recipe)
{
    ApplySliderValues(&mouthHeight, true);
    const wchar_t *names[18] = {L"UH_SHP_01a_0",  L"UH_SHP_02a_0",  L"UH_CHM_07a_0",  L"UH_CHM_08a_0", L"UH_CHM_09a_0",
                                L"UHM_CHM_08a_0", L"UEM_CHM_08a_0", L"ULM_CHM_08a_0", L"UH_CHM_10a_0", L"UH_CHM_11a_0",
                                L"UHM_CEF_01a_0", L"UEM_CEF_01a_0", L"ULM_CEF_01a_0", L"UH_CDM_05a_0", L"UH_CDM_07a_0",
                                L"UH_CHF_05a_0",  L"UH_JAW_01a_0",  L"UH_JAW_11a_0"};
    int e4[18] = {0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0};
    ECBase::ECDynArray<HeadPreset::ModelWeight> tmp(0);

    ECBase::ECDynArray<ECBase::ECString> &strings = morphRecipe->names;
    ECBase::ECString *morphName;
    if (3 < strings.InlineSize())
    {
        ECBase::ECString *volatile *p = &strings.RawFirstRef();
        morphName = &(*p)[3];
    }
    else
    {
        morphName = &ECBase::ECDynArray<ECBase::ECString>::s_default;
    }

    if (morphName->size() != 0)
    {
        SetMouthHeight(0.0f);
        SetLipSize(0.0f);
        SetMouthWidth(0.0f);
        SetOverbiteUnderbite(0.0f);
        SetCheekboneDepth(0.0f);
        SetCheekboneWidth(0.0f);
        SetCheekShallowFull(0.0f);
        SetCheekboneHeight(0.0f);
        SetCheekWidth(0.0f);
        SetChinHeight(0.0f);
        SetChinDepth(0.0f);
        SetChinWidth(0.0f);
        SetJawWidth(0.0f);
        unsigned i = 0;
        do
        {
            const wchar_t *s = names[i];
            float fVar6 = GetMorphTargetWeight(s);
            if (s_morphWeightThreshold < fVar6 || fVar6 < -0.001f)
            {
                SetSliderTargetWeight(s, 0.0f, true, e4[i], false);
            }
            ++i;
        } while (i < 18);
    }

    unsigned char g = sourceCreature->GetGender();
    if (g == ScriptConst::GENDER_MALE)
    {
        SetBlushColor(0.0f);
        SetEyeShadowColor(0.0f);
        SetLipColor(0.0f);
        if (sourceCreature->GetRacialType() == 2)
            SetStubble(0.0f);
        goto done;
    }
    else
    {
        SetBeard(0.0f);
    }
    SetStubble(0.0f);
done:
    HeadPreset *src = morphRecipe;
    recipe->names = src->names;
    recipe->names2 = src->names2;
    static_cast<std::vector<HeadPreset::ModelWeight> &>(recipe->weights) =
        static_cast<const std::vector<HeadPreset::ModelWeight> &>(src->weights);
    reinterpret_cast<MorphMatParamList &>(recipe->values) = reinterpret_cast<const MorphMatParamList &>(src->values);
    reinterpret_cast<MorphMatVecParamList &>(recipe->materials) =
        reinterpret_cast<const MorphMatVecParamList &>(src->materials);
    reinterpret_cast<MorphTextureParamList &>(recipe->textures) =
        reinterpret_cast<const MorphTextureParamList &>(src->textures);
}

// FUNCTION: 0x00809D50
void GUI::GUIPaperdoll::BuildAndApplyHeadMorph(int unused)
{
    if (!paperCreature.Get())
        return;
    if (!paperCreature.Get()->CCObject::GetCurrentModel())
        return;
    if (flagD8)
        return;
    flagD8 = 1;
    HeadPreset preset;

    BuildMorphRecipe(&preset);
    GraphicsStructures::Object **model = &headMorphModel;
    flagD8 = 0;
    ComposeMorphTask::ReloadPartModel(model, &preset.names, &vec1D4);
    GraphicsStructures::GraphicsStructuresManager::Get()->AddObjectMorphTargets(
        static_cast<Graphics::IBaseObject *>(*model), L"Head_Morph", &preset);
    CCCreature *o1 = paperCreature.Get();
    CAppearance *app = o1->appearance;
    app->morphRef.operator=(*(const Multithreading::SynchSafePointer<void> *)(*model)->GetMorphSafePointer());
    CCCreature *o2 = paperCreature.Get();
    RefreshPaperCreature(o2->appearance);
    {
        Multithreading::SynchSafePointer<void> tmp((void *)0);
        CCCreature *o3 = paperCreature.Get();
        CAppearance *app3 = o3->appearance;
        app3->morphRef.operator=(tmp);
    }
    (*model)->ClearMorph();
    if (paperdollMode == 1)
    {
        CCCreature *o4 = paperCreature.Get();
        Graphics::IBaseObject *mo = static_cast<Graphics::IBaseObject *>(o4->CCObject::GetCurrentModel());
        GraphicsStructures::Object *x = static_cast<GraphicsStructures::Object *>(mo);
        x->SetPlaceXYZ(&creaturePosition.x);
        x->SetOrientation(&creatureOrientation);
    }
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

// FUNCTION: 0x00809F50
void GUI::GUIPaperdoll::LoadHeadPresetFile(void *structReader, bool applyRaceRule)
{
    typedef ECBase::ECString (Gff4::StructReader::ListPointer::*ReadStringElement)(unsigned int) const;
    const ReadStringElement readString = reinterpret_cast<ReadStringElement>(&Gff4::ListReader::GetElement);
    Gff4::StructReader *file = static_cast<Gff4::StructReader *>(structReader);

    {
        Gff4::StructReader::ListPointer names;
        file->MakeListReader(&names, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphParts));
        const bool valid = names.data != 0 && names.offset != ~0u;
        if (valid)
        {
            // The loop condition reads the list words again on every pass. Without the
            // barrier VC8 carries the words of the validity test into the first pass as
            // two register candidates; they are counted in the loop's header and latch
            // blocks and reverse the colouring order of `this`, the reader and the index.
            _ReadWriteBarrier();
            for (unsigned int i = 0; i < StringCount(names, valid); ++i)
                morphRecipe->names[i] = (names.*readString)(i);
        }
    }
    {
        Gff4::StructReader::ListPointer names2;
        file->MakeListReader(&names2, file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphTintFileNames));
        const bool valid2 = names2.data != 0 && names2.offset != ~0u;
        if (valid2)
        {
            _ReadWriteBarrier(); // as above
            for (unsigned int i = 0; i < StringCount(names2, valid2); ++i)
            {
                if ((names2.*readString)(i).size() > 0)
                    morphRecipe->names2[i] = (names2.*readString)(i);
            }
        }
    }

    Gff4::ListReader morphs = file->ReadList(file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphModelParams));
    if (morphs.first != 0)
    {
        for (unsigned int i = 0; i < StructCount(morphs); ++i)
        {
            Gff4::StructReader element = morphs.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                float fallback = 0.0f;
                SetMorphTargetWeight(element.ReadWStringById(Gff4::FieldId::MorphModelName, ECBase::ECString()),
                                     ReadFloatField(element, Gff4::FieldId::MorphModelValue, &fallback), false);
            }
        }
    }

    Gff4::ListReader values = file->ReadList(file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphMatParams));
    if (values.first != 0)
    {
        for (unsigned int i = 0; i < StructCount(values); ++i)
        {
            Gff4::StructReader element = values.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                HeadPreset::MaterialValue value;
                value.name = element.ReadWStringById(Gff4::FieldId::MorphMatNodeName, ECBase::ECString());
                value.value = element.ReadWStringById(Gff4::FieldId::MorphMatParamName, ECBase::ECString());
                value.component = ReadDwordField(element, Gff4::FieldId::MorphMatParamIndex, 0);
                value.weight = ReadFloatField(element, Gff4::FieldId::MorphMatParamValue, 0.0f);
                ECBase::ECDynArray<HeadPreset::MaterialValue> &entries = morphRecipe->values;
                entries.push_back(value);
            }
        }
    }

    Gff4::ListReader vectors = file->ReadList(file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphMatVecParams));
    if (vectors.first != 0)
    {
        for (unsigned int i = 0; i < StructCount(vectors); ++i)
        {
            Gff4::StructReader element = vectors.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                HeadPreset::MaterialVector vector(Math::VectorUA4f::Uninitialized);
                vector.material = element.ReadWStringById(Gff4::FieldId::MorphMatNodeName, ECBase::ECString());
                vector.parameter = element.ReadWStringById(Gff4::FieldId::MorphMatParamName, ECBase::ECString());
                vector.component = ReadDwordField(element, Gff4::FieldId::MorphMatParamIndex, 0);
                Math::Vector4f fallback(0.0f, 0.0f, 0.0f, 1.0f);
                __declspec(align(16)) Math::VectorUA4f read(Math::VectorUA4f::Uninitialized);
                element.ReadFloatVector4(
                    &read, element.GetTemplateView().FindFieldById(Gff4::FieldId::MorphMatParamVector), &fallback.x);
                vector.vector.Math::VectorUA4f::VectorUA4f(read);
                ECBase::ECDynArray<HeadPreset::MaterialVector> &entries = morphRecipe->materials;
                entries.push_back(vector);
            }
        }
    }

    Gff4::ListReader textures = file->ReadList(file->GetTemplateView().FindFieldById(Gff4::FieldId::MorphTextures));
    if (textures.first != 0)
    {
        for (unsigned int i = 0; i < StructCount(textures); ++i)
        {
            Gff4::StructReader element = textures.GetStructElement(i);
            if (element.dataPtr != 0)
            {
                HeadPreset::Texture texture;
                texture.part = element.ReadWStringById(Gff4::FieldId::MorphTexNodeName, ECBase::ECString());
                texture.parameter = element.ReadWStringById(Gff4::FieldId::MorphTexParamName, ECBase::ECString());
                texture.texture = element.ReadWStringById(Gff4::FieldId::MorphTexName, ECBase::ECString());
                ECBase::ECDynArray<HeadPreset::Texture> &entries = morphRecipe->textures;
                entries.push_back(texture);
            }
        }
    }

    BuildTattooList(&tattoos);
    if (applyRaceRule && ((sourceCreature->stats.Get()->GetBackground() == 1 && sourceCreature->GetRacialType() == 2) ||
                          (sourceCreature->stats.Get()->GetBackground() == 2 && sourceCreature->GetRacialType() == 1)))
    {
        flagD8 = 1;
        SetTattoo(1.0f);
        flagD8 = 0;
    }
}

// FUNCTION: 0x0080AB30
void GUI::GUIPaperdoll::KeepNonSliderTargets()
{
    struct
    {
        float first;
        int rest[49];
    } vals;
    vals.first = 0.0f;
    memset(vals.rest, 0, 0xc4);
    ApplySliderValues(&vals, false);
    static_cast<std::vector<HeadPreset::ModelWeight> &>(vec1E8) =
        static_cast<const std::vector<HeadPreset::ModelWeight> &>(morphRecipe->weights);
}

// FUNCTION: 0x0080AB80
void GUI::GUIPaperdoll::LoadHeadPresetByName(const ECBase::ECString *key)
{
    Resources name = Resources::Find((void *)key, DAT_00AF046C);
    if (name.resource == 0)
        return;
    {
        unsigned size = (unsigned)name.Size();
        void *data = name.Data();
        unsigned viewStorage[2];
        Gff4::ImageView &view = *reinterpret_cast<Gff4::ImageView *>(viewStorage);
        view.unk0 = (unsigned int)data;
        view.unk4 = size;
        if (data != 0 && size > 0x1c && *(int *)data == 0x20464647 && ((int *)data)[1] == 0x302e3456)
        {
            int reader[4];
            view.GetRootStructReader(reader);
            LoadHeadPresetFile(reader, true);
        }
    }
}

// FUNCTION: 0x0080AC50
void GUI::GUIPaperdoll::LoadHeadPreset(float preset, bool refresh, bool queue)
{
    if (!queue && refresh)
    {
        if (paperCreature.Get() != 0)
        {
            if (paperCreature.Get() != 0)
            {
                CCObject *o = paperCreature.Get();
                Graphics::IBaseObject *m = static_cast<Graphics::IBaseObject *>(o->CCObject::GetCurrentModel());
                m->ClearMorph();
            }
        }
    }
    ResetMorphEditor();
    headPreset = preset;
    int race = GetHeroRaceGenderIndex();
    CharGenMorphConfig *cfg = CharGenMorphConfig::Get();
    const ECBase::ECDynArray<ECBase::ECString> &list = cfg->headPresets[race];
    LoadHeadPresetByName(&list[(unsigned)headPreset]);
    ReadSlidersFromRecipe();
    KeepNonSliderTargets();
    if (refresh)
    {
        if (queue)
        {
            QueueMorphUpdate();
        }
        else
        {
            BuildAndApplyHeadMorph(1);
        }
    }
    if (lister2d0 != 0)
    {
        lister2d0->_purecall();
    }
}

// FUNCTION: 0x0080AD80
void GUI::GUIPaperdoll::SetHeadPreset(float value)
{
    LoadHeadPreset(value, true, true);
}

static __forceinline unsigned ColorCount(ECBase::ECDynArray<ECBase::ECString> GUI::CharGenMorphConfig::*colors)
{
    const GUI::CharGenMorphConfig *config = GUI::CharGenMorphConfig::Get();
    return (config->*colors).size();
}

// FUNCTION: 0x0080ADA0
void GUI::GUIPaperdoll::BuildSliderEntries(std::vector<SliderEntry> *sliders)
{
    sliders->push_back(
        SliderEntry(0, 0x5b7cc, &GUIPaperdoll::SetMouthHeight, &GUIPaperdoll::GetMouthHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(1, 0x5b7cd, &GUIPaperdoll::SetLipSize, &GUIPaperdoll::GetLipSize, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(2, 0x5b7ce, &GUIPaperdoll::SetMouthWidth, &GUIPaperdoll::GetMouthWidth, false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(3, 0x5b7cf, &GUIPaperdoll::SetOverbiteUnderbite, &GUIPaperdoll::GetOverbiteUnderbite,
                                   false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(10, 0x5b7b9, &GUIPaperdoll::SetEyeShape, &GUIPaperdoll::GetEyeShape, true, 0.0f, 4.0f));
    sliders->push_back(
        SliderEntry(4, 0x5b7bc, &GUIPaperdoll::SetEyeSpacing, &GUIPaperdoll::GetEyeSpacing, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(5, 0x5b7bd, &GUIPaperdoll::SetEyeHeight, &GUIPaperdoll::GetEyeHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(6, 0x5b7ba, &GUIPaperdoll::SetEyeSize, &GUIPaperdoll::GetEyeSize, false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(7, 0x5b7be, &GUIPaperdoll::SetEyeColor, &GUIPaperdoll::GetEyeColor, true, 0.0f,
                                   static_cast<float>(ColorCount(&CharGenMorphConfig::eyeColors)) - 1.0));
    sliders->push_back(SliderEntry(11, 0x5b7d1, &GUIPaperdoll::SetCheekboneDepth, &GUIPaperdoll::GetCheekboneDepth,
                                   false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(12, 0x5b7d3, &GUIPaperdoll::SetCheekboneWidth, &GUIPaperdoll::GetCheekboneWidth,
                                   false, -1.0f, 1.0f));
    sliders->push_back(SliderEntry(13, 0x5b7d4, &GUIPaperdoll::SetCheekShallowFull, &GUIPaperdoll::GetCheekShallowFull,
                                   false, 0.0f, 1.0f));
    sliders->push_back(SliderEntry(14, 0x5b7d5, &GUIPaperdoll::SetCheekboneHeight, &GUIPaperdoll::GetCheekboneHeight,
                                   false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(15, 0x5b7d2, &GUIPaperdoll::SetCheekWidth, &GUIPaperdoll::GetCheekWidth, false, 0.0f, 1.0f));
    sliders->push_back(
        SliderEntry(16, 0x5b7bf, &GUIPaperdoll::SetBrowDepth, &GUIPaperdoll::GetBrowDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(17, 0x5b7c0, &GUIPaperdoll::SetBrowHeight, &GUIPaperdoll::GetBrowHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(18, 0x5b7d6, &GUIPaperdoll::SetChinHeight, &GUIPaperdoll::GetChinHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(19, 0x5b7d7, &GUIPaperdoll::SetChinDepth, &GUIPaperdoll::GetChinDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(20, 0x5b7d8, &GUIPaperdoll::SetChinWidth, &GUIPaperdoll::GetChinWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(21, 0x5b7d9, &GUIPaperdoll::SetJawWidth, &GUIPaperdoll::GetJawWidth, false, -1.0f, 1.0f));
    {
        float shapes = static_cast<float>(static_cast<unsigned>(GetNoseShapeCount()));
        sliders->push_back(
            SliderEntry(30, 0x5b7c2, &GUIPaperdoll::SetNoseShape, &GUIPaperdoll::GetNoseShape, true, 0.0f, shapes));
    }
    sliders->push_back(
        SliderEntry(22, 0x5b7c7, &GUIPaperdoll::SetBridgeDepth, &GUIPaperdoll::GetBridgeDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(23, 0x5b7c8, &GUIPaperdoll::SetBridgeWidth, &GUIPaperdoll::GetBridgeWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(24, 0x5b7c5, &GUIPaperdoll::SetNoseHeight, &GUIPaperdoll::GetNoseHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(25, 0x5b7c4, &GUIPaperdoll::SetNoseDepth, &GUIPaperdoll::GetNoseDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(26, 0x5b7c9, &GUIPaperdoll::SetTipWidth, &GUIPaperdoll::GetTipWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(27, 0x5b7c3, &GUIPaperdoll::SetNoseSize, &GUIPaperdoll::GetNoseSize, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(28, 0x5b7ca, &GUIPaperdoll::SetTipDepth, &GUIPaperdoll::GetTipDepth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(29, 0x5b7c6, &GUIPaperdoll::SetNostrilWidth, &GUIPaperdoll::GetNostrilWidth, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(31, 0x5b7db, &GUIPaperdoll::SetEarHeight, &GUIPaperdoll::GetEarHeight, false, -1.0f, 1.0f));
    sliders->push_back(
        SliderEntry(32, 0x5b7dc, &GUIPaperdoll::SetEarSize, &GUIPaperdoll::GetEarSize, false, -1.0f, 1.0f));
    // Match VC8 SP1 stack-slot partitioning between sliders 0..33 and 34..60.
    switch (0)
    {
    default:
        sliders->push_back(SliderEntry(33, 0x5b7dd, &GUIPaperdoll::SetNeckThickness, &GUIPaperdoll::GetNeckThickness,
                                       false, -1.0f, 1.0f));
        {
            float tattoos = static_cast<float>(static_cast<unsigned>(GetTattooCount())) - 0.999f;
            sliders->push_back(
                SliderEntry(34, 0x5b7ad, &GUIPaperdoll::SetTattoo, &GUIPaperdoll::GetTattoo, true, 0.0f, tattoos));
        }
    }
    sliders->push_back(SliderEntry(35, 0x5b7ae, &GUIPaperdoll::SetTattooColor, &GUIPaperdoll::GetTattooColor, true,
                                   0.0f, static_cast<float>(ColorCount(&CharGenMorphConfig::tattooColors)) - 1.0));
    sliders->push_back(SliderEntry(36, 0x5b7af, &GUIPaperdoll::SetTattooIntensity, &GUIPaperdoll::GetTattooIntensity,
                                   false, 0.4f, 1.0f));
    sliders->push_back(
        SliderEntry(37, 0x5b7b4, &GUIPaperdoll::SetEyebrows, &GUIPaperdoll::GetEyebrows, true, -1.0f, 3.0f));
    {
        int race = GetHeroRaceGenderIndex();
        const CharGenMorphConfig *config = CharGenMorphConfig::Get();
        const unsigned count = config->headPresets[race].size();
        sliders->push_back(SliderEntry(40, L"", &GUIPaperdoll::SetHeadPreset, &GUIPaperdoll::GetHeadPreset, true, 0.0f,
                                       (float)count - 1.0));
    }
    {
        int race = GetHeroRaceGenderIndex();
        const CharGenMorphConfig *config = CharGenMorphConfig::Get();
        const unsigned count = config->list70[race].size();
        sliders->push_back(
            SliderEntry(41, 0x5b7b0, &GUIPaperdoll::SetHair, &GUIPaperdoll::GetHair, true, 0.0f, (float)count - 1.0));
    }
    sliders->push_back(SliderEntry(50, 0x5b7df, &GUIPaperdoll::SetPortraitLookUpDown,
                                   &GUIPaperdoll::GetPortraitLookUpDown, false, -30.0f, 30.0f));
    sliders->push_back(SliderEntry(51, 0x5b7e0, &GUIPaperdoll::SetPortraitTurnLeftRight,
                                   &GUIPaperdoll::GetPortraitTurnLeftRight, false, -45.0f, 45.0f));
    sliders->push_back(SliderEntry(52, 0x5b7e1, &GUIPaperdoll::SetPortraitCameraDistance,
                                   &GUIPaperdoll::GetPortraitCameraDistance, false, 0.5f, 0.72f));
    sliders->push_back(SliderEntry(53, 0x5b7e2, &GUIPaperdoll::SetPortraitMoveLeftRight,
                                   &GUIPaperdoll::GetPortraitMoveLeftRight, false, -0.036f, 0.036f));
    sliders->push_back(SliderEntry(54, 0x5b7e3, &GUIPaperdoll::SetPortraitMoveUpDown,
                                   &GUIPaperdoll::GetPortraitMoveUpDown, false, -0.02f, 0.1f));
    sliders->push_back(SliderEntry(56, 0x5b7e4, &GUIPaperdoll::SetPortraitBackground,
                                   &GUIPaperdoll::GetPortraitBackground, true, 1.0f, 20.0f));
    {
        float expressions = GetPortraitExpressionMax();
        sliders->push_back(SliderEntry(57, 0x5b7e5, &GUIPaperdoll::SetPortraitExpression,
                                       &GUIPaperdoll::GetPortraitExpression, false, 0.0f, expressions));
    }
    if (paperCreature.Get()->GetGender() == 1)
    {
        int race = GetHeroRaceGenderIndex();
        const CharGenMorphConfig *beardConfig = CharGenMorphConfig::Get();
        if (beardConfig->beards[race].size() != 0)
        {
            race = GetHeroRaceGenderIndex();
            const CharGenMorphConfig *config = CharGenMorphConfig::Get();
            const unsigned count = config->beards[race].size();
            sliders->push_back(SliderEntry(42, 0x5b7b1, &GUIPaperdoll::SetBeard, &GUIPaperdoll::GetBeard, true, 0.0f,
                                           (float)count - 1.0));
            sliders->push_back(SliderEntry(43, 0x5b7b2, &GUIPaperdoll::SetHairColor, &GUIPaperdoll::GetHairColor, true,
                                           0.0f,
                                           static_cast<float>(ColorCount(&CharGenMorphConfig::hairColors)) - 1.0));
        }
        else
        {
            sliders->push_back(SliderEntry(43, 0x5b7b3, &GUIPaperdoll::SetHairColor, &GUIPaperdoll::GetHairColor, true,
                                           0.0f,
                                           static_cast<float>(ColorCount(&CharGenMorphConfig::hairColors)) - 1.0));
        }
        if (sourceCreature->GetRacialType() != 2)
        {
            sliders->push_back(
                SliderEntry(38, 0x5b7b5, &GUIPaperdoll::SetStubble, &GUIPaperdoll::GetStubble, true, 0.0f, 15.0f));
            sliders->push_back(SliderEntry(39, 0x5b7b6, &GUIPaperdoll::SetEyebrowColor, &GUIPaperdoll::GetEyebrowColor,
                                           true, 0.0f,
                                           static_cast<float>(ColorCount(&CharGenMorphConfig::eyebrowColors)) - 1.0));
        }
        else
        {
            sliders->push_back(SliderEntry(39, 0x5b7b7, &GUIPaperdoll::SetEyebrowColor, &GUIPaperdoll::GetEyebrowColor,
                                           true, 0.0f,
                                           static_cast<float>(ColorCount(&CharGenMorphConfig::eyebrowColors)) - 1.0));
        }
    }
    else
    {
        sliders->push_back(SliderEntry(43, 0x5b7b3, &GUIPaperdoll::SetHairColor, &GUIPaperdoll::GetHairColor, true,
                                       0.0f, static_cast<float>(ColorCount(&CharGenMorphConfig::hairColors)) - 1.0));
        sliders->push_back(SliderEntry(46, 0x5b7a7, &GUIPaperdoll::SetBlushColor, &GUIPaperdoll::GetBlushColor, true,
                                       0.0f, static_cast<float>(ColorCount(&CharGenMorphConfig::blushColors)) - 1.0));
        sliders->push_back(SliderEntry(47, 0x5b7a8, &GUIPaperdoll::SetBlushIntensity, &GUIPaperdoll::GetBlushIntensity,
                                       false, 0.0f, 1.0f));
        sliders->push_back(SliderEntry(8, 0x5b7ab, &GUIPaperdoll::SetEyeShadowColor, &GUIPaperdoll::GetEyeShadowColor,
                                       true, 0.0f,
                                       static_cast<float>(ColorCount(&CharGenMorphConfig::eyeShadowColors)) - 1.0));
        sliders->push_back(SliderEntry(9, 0x5b7ac, &GUIPaperdoll::SetEyeShadowIntensity,
                                       &GUIPaperdoll::GetEyeShadowIntensity, false, 0.0f, 1.0f));
        sliders->push_back(SliderEntry(48, 0x5b7a9, &GUIPaperdoll::SetLipColor, &GUIPaperdoll::GetLipColor, true, 0.0f,
                                       static_cast<float>(ColorCount(&CharGenMorphConfig::lipColors)) - 1.0));
        sliders->push_back(SliderEntry(49, 0x5b7aa, &GUIPaperdoll::SetLipIntensity, &GUIPaperdoll::GetLipIntensity,
                                       false, 0.0f, 1.0f));
        sliders->push_back(SliderEntry(39, 0x5b7b7, &GUIPaperdoll::SetEyebrowColor, &GUIPaperdoll::GetEyebrowColor,
                                       true, 0.0f,
                                       static_cast<float>(ColorCount(&CharGenMorphConfig::eyebrowColors)) - 1.0));
    }
    sliders->push_back(SliderEntry(44, 0x5b7a5, &GUIPaperdoll::SetSkinComplexion, &GUIPaperdoll::GetSkinComplexion,
                                   true, 0.0f,
                                   static_cast<float>(ColorCount(&CharGenMorphConfig::skinComplexions)) - 1.0));
    sliders->push_back(SliderEntry(45, 0x5b7a6, &GUIPaperdoll::SetSkinTone, &GUIPaperdoll::GetSkinTone, true, 0.0f,
                                   static_cast<float>(ColorCount(&CharGenMorphConfig::skinTones)) - 1.0));
}

// From src/GUI/0x00802AB0_GUI_GUIPaperdoll_SetMorphMaterialVector.cpp
#include <windows.h>
#include "GUI/GUIPaperdoll.h"
#include "Math/VectorUA4f.h"

template <> void std::vector<GUI::HeadPreset::MaterialVector>::push_back(const GUI::HeadPreset::MaterialVector &);

static __forceinline unsigned AppendMaterialVector(ECBase::ECDynArray<GUI::HeadPreset::MaterialVector> &materials,
                                                   const GUI::HeadPreset::MaterialVector &entry)
{
    const unsigned count = materials.InlineSize();
    materials.push_back(entry);
    return count;
}

// FUNCTION: 0x00802AB0
void GUI::GUIPaperdoll::SetMorphMaterialVector(const ECBase::ECString &part, const ECBase::ECString &parameter,
                                               int component, const Math::VectorUA4f &vector4)
{
    const ECBase::ECString *p1 = &part;
    const ECBase::ECString *p2 = &parameter;
    int idx = FindMorphMaterialVectorParam(*p1, *p2, component);
    if (idx < 0)
    {
        HeadPreset::MaterialVector entry;
        idx = 0;
        entry.material = *p1;
        entry.parameter = *p2;
        entry.component = component;
        HeadPreset *data = morphRecipe;
        idx = static_cast<int>(AppendMaterialVector(data->materials, entry));
    }
    HeadPreset *data = morphRecipe;
    HeadPreset::MaterialVector &target = data->materials[static_cast<unsigned>(idx)];
    target.vector.Math::VectorUA4f::VectorUA4f(static_cast<const void *>(&vector4));
}

#include "GUI/GUIPaperdoll.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"

extern const unsigned int DAT_00AF046C;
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

// FUNCTION: 0x007BA7F0
void GUI::GUIPaperdoll::ReadCharFile(void *fileName, CharData *out)
{
    const ECBase::ECString &name = *static_cast<const ECBase::ECString *>(fileName);
    Resources resource = Resources::Find(name, DAT_00AF046C);
    if (!resource.resource)
        return;
    unsigned int size = resource.Size();
    Gff4::ImageView image(resource.Data(), size);
    if (!image.IsValid())
        return;
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    Gff4::StructReader character = root.GetStructField(FindField(root, Gff4::FieldId::CharApp));

    out->a58.Set(ReadByteById(character, Gff4::FieldId::CharGender, 0));
    out->a68.Set(ReadDwordById(character, Gff4::FieldId::CharRace, 0));
    out->a78.Set(ReadDwordById(character, Gff4::FieldId::CharClass, 0));
    out->a88.Set(ReadDwordById(character, Gff4::FieldId::CharBack, 0));
    out->a98.Set(character.ReadWStringById(Gff4::FieldId::CharName, ECBase::ECString()));

    Gff4::ListReader attributes = ReadListById(character, Gff4::FieldId::CharAttributes);
    if (attributes.first)
    {
        const unsigned int *count = attributes.first;
        ECBase::ECDynArray<SmartData::Attribute<unsigned int> > *ids = out->aC0.GetValueAddress();
        ECBase::ECDynArray<SmartData::Attribute<int> > *points = out->aDC.GetValueAddress();
        for (unsigned int i = 0; i < (count ? *count : 0); ++i, count = attributes.first)
        {
            Gff4::StructReader element = attributes.GetStructElement(i);
            if (element.dataPtr)
            {
                unsigned int id = 0;
                int point = 0;
                id = ReadDwordById(element, Gff4::FieldId::CharAttributeID, id);
                point =
                    ReadDwordById(element, Gff4::FieldId::CharAttributePoints, reinterpret_cast<unsigned int &>(point));
                ids->push_back(id);
                points->push_back(point);
            }
        }
        out->aC0.NotifyObservers();
        out->aDC.NotifyObservers();
    }
    ReadUniqueValues<int>(character, Gff4::FieldId::CharAbilities, out->aF8);
    ReadUniqueValues<float>(character, Gff4::FieldId::CharPortrait, out->a114);
    out->a130.Set(name);
}

#include "GUI/GUIPaperdoll.h"
#include "GUI/CharGenMorphConfig.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "Gff4/FieldIds.h"
#include "Gff4/Field.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatListRef.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include <stdio.h>
#include <string.h>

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

// FUNCTION: 0x007BE490
void GUI::GUIPaperdoll::WriteCharFile(const ECString &path)
{
    CCCreature *creature = sourceCreature;
    if (!creature || !creature->stats.Get() || !creature->appearance || !morphRecipe)
        return;

    BuildAndApplyHeadMorph(1);
    FlatFile file('RAHC', '1.0V');

    Gff4::Template model(' dom');
    Add(model, Gff4::FieldId::MorphModelName, 14);
    Add(model, Gff4::FieldId::MorphModelValue, 8);
    unsigned modelId = file.AddAlignedTemplate(&model);

    Gff4::Template material(' tam');
    Add(material, Gff4::FieldId::MorphMatNodeName, 14);
    Add(material, Gff4::FieldId::MorphMatParamName, 14);
    Add(material, Gff4::FieldId::MorphMatParamIndex, 5);
    Add(material, Gff4::FieldId::MorphMatParamValue, 8);
    unsigned materialId = file.AddAlignedTemplate(&material);

    Gff4::Template materialVector('4tam');
    Add(materialVector, Gff4::FieldId::MorphMatNodeName, 14);
    Add(materialVector, Gff4::FieldId::MorphMatParamName, 14);
    Add(materialVector, Gff4::FieldId::MorphMatParamIndex, 5);
    Add(materialVector, Gff4::FieldId::MorphMatParamVector, 12);
    unsigned materialVectorId = file.AddAlignedTemplate(&materialVector);

    Gff4::Template texture('4tam');
    Add(texture, Gff4::FieldId::MorphTexNodeName, 14);
    Add(texture, Gff4::FieldId::MorphTexParamName, 14);
    Add(texture, Gff4::FieldId::MorphTexName, 14);
    unsigned textureId = file.AddAlignedTemplate(&texture);

    Gff4::Template morph(' POM');
    Add(morph, Gff4::FieldId::MorphName, 14);
    Add(morph, Gff4::FieldId::MorphParts, 0x8000000e);
    Add(morph, Gff4::FieldId::MorphTintFileNames, 0x8000000e);
    Add(morph, Gff4::FieldId::MorphModelParams, modelId | 0xc0000000);
    Add(morph, Gff4::FieldId::MorphMatParams, materialId | 0xc0000000);
    Add(morph, Gff4::FieldId::MorphMatVecParams, materialVectorId | 0xc0000000);
    Add(morph, Gff4::FieldId::MorphTextures, textureId | 0xc0000000);
    unsigned morphId = file.AddAlignedTemplate(&morph);

    Gff4::Template ability('TLBA');
    Add(ability, Gff4::FieldId::CharAttributeID, 4);
    Add(ability, Gff4::FieldId::CharAttributePoints, 5);
    unsigned abilityId = file.AddAlignedTemplate(&ability);

    Gff4::Template appearance('RPPA');
    Add(appearance, Gff4::FieldId::CharGender, 0);
    Add(appearance, Gff4::FieldId::CharRace, 5);
    Add(appearance, Gff4::FieldId::CharClass, 5);
    Add(appearance, Gff4::FieldId::CharBack, 5);
    Add(appearance, Gff4::FieldId::CharName, 14);
    Add(appearance, Gff4::FieldId::CharAbilities, 0x80000005);
    Add(appearance, Gff4::FieldId::CharPortrait, 0x80000008);
    Add(appearance, Gff4::FieldId::CharAttributes, abilityId | 0xc0000000);
    unsigned appearanceId = file.AddAlignedTemplate(&appearance);

    Gff4::Template top(' POT');
    Add(top, Gff4::FieldId::CharMOP, morphId | 0x40000000);
    Add(top, Gff4::FieldId::CharApp, appearanceId | 0x40000000);
    Add(top, Gff4::FieldId::CharHeadName, 14);
    file.SetRootTemplate(&top);

    FlatRef morphRef;
    {
        FlatRef fields, listStorage;
        file.GetRootRef(&fields)->GetFieldRefById(reinterpret_cast<Gff4::FieldRef *>(&morphRef),
                                                  Gff4::FieldId::CharMOP);
        morphRef.SetStringField(Gff4::FieldId::MorphName, &ECString(L"Head_Morph"));
        morphRef.SetOffsetFieldById(
            Gff4::FieldId::MorphParts,
            file.CreateStringList(morphRecipe->names.size(), static_cast<const ECString *>(morphRecipe->names.At(0))));
        morphRef.SetOffsetFieldById(Gff4::FieldId::MorphTintFileNames,
                                    file.CreateStringList(morphRecipe->names2.size(),
                                                          static_cast<const ECString *>(morphRecipe->names2.At(0))));

        ECDynArray<HeadPreset::ModelWeight> &weights = morphRecipe->weights;
        if (weights.size() > 0)
        {
            unsigned offset = file.AllocStructArray(modelId, weights.size(), 0);
            morphRef.SetOffsetFieldById(Gff4::FieldId::MorphModelParams, offset);
            for (unsigned i = 0; i < morphRecipe->weights.InlineSize(); ++i)
            {
                FlatRef &element = fields;
                static_cast<FlatRef *>(file.GetOffsetFirstRefAt(&listStorage, offset))
                    ->GetStructListElement(&element, i);
                HeadPreset::ModelWeight *weight = static_cast<HeadPreset::ModelWeight *>(morphRecipe->weights.At(i));
                GraphicsStructures::ObjectBlueprint *blueprint =
                    static_cast<GraphicsStructures::ObjectBlueprint *>(weight->handle.Get());
                SetString(element, Gff4::FieldId::MorphModelName, blueprint->name);
                SetFloat(element, Gff4::FieldId::MorphModelValue,
                         static_cast<HeadPreset::ModelWeight *>(morphRecipe->weights.At(i))->weight);
            }
        }
        if (morphRecipe->values.size())
        {
            unsigned offset = file.AllocStructArray(materialId, morphRecipe->values.size(), 0);
            morphRef.SetOffsetFieldById(Gff4::FieldId::MorphMatParams, offset);
            for (unsigned i = 0; i < morphRecipe->values.size(); ++i)
            {
                FlatRef &element = listStorage;
                ListElement(file, offset, i, fields, element);
                SetString(element, Gff4::FieldId::MorphMatNodeName, morphRecipe->values[i].name);
                SetString(element, Gff4::FieldId::MorphMatParamName, morphRecipe->values[i].value);
                SetDword(element, Gff4::FieldId::MorphMatParamIndex,
                         reinterpret_cast<const unsigned &>(morphRecipe->values[i].component));
                SetFloat(element, Gff4::FieldId::MorphMatParamValue, morphRecipe->values[i].weight);
            }
        }
        if (morphRecipe->materials.size())
        {
            unsigned offset = file.AllocStructArray(materialVectorId, morphRecipe->materials.size(), 0);
            SetOffset(morphRef, Gff4::FieldId::MorphMatVecParams, offset);
            for (unsigned i = 0; i < morphRecipe->materials.size(); ++i)
            {
                FlatRef &element = listStorage;
                ListElement(file, offset, i, fields, element);
                WriteString(element, Gff4::FieldId::MorphMatNodeName, morphRecipe->materials[i].material);
                WriteString(element, Gff4::FieldId::MorphMatParamName, morphRecipe->materials[i].parameter);
                SetDword(element, Gff4::FieldId::MorphMatParamIndex, morphRecipe->materials[i].component);
                SetVector(element, Gff4::FieldId::MorphMatParamVector, &morphRecipe->materials[i].vector);
            }
        }
        if (morphRecipe->textures.size())
        {
            unsigned offset = file.AllocStructArray(textureId, morphRecipe->textures.size(), 0);
            SetOffset(morphRef, Gff4::FieldId::MorphTextures, offset);
            for (unsigned i = 0; i < morphRecipe->textures.size(); ++i)
            {
                FlatRef &element = listStorage;
                ListElement(file, offset, i, fields, element);
                WriteString(element, Gff4::FieldId::MorphTexNodeName, morphRecipe->textures[i].part);
                WriteString(element, Gff4::FieldId::MorphTexParamName, morphRecipe->textures[i].parameter);
                WriteString(element, Gff4::FieldId::MorphTexName, morphRecipe->textures[i].texture);
            }
        }
    }

    CAppearance *looks = sourceCreature->appearance;
    CCCreatureStats *stats = sourceCreature->stats.Get();
    FlatRef appearanceRef;
    {
        FlatRef storage;
        FlatRef *root = file.GetRootRef(&storage);
        root->GetFieldRef(&appearanceRef, FindField(*root, Gff4::FieldId::CharApp));
    }
    unsigned char gender = looks->gender;
    appearanceRef.SetByteField(FindField(appearanceRef, Gff4::FieldId::CharGender), &gender);
    SetDword(appearanceRef, Gff4::FieldId::CharRace, stats->GetRacialType());
    SetDword(appearanceRef, Gff4::FieldId::CharClass, stats->GetClass());
    SetDword(appearanceRef, Gff4::FieldId::CharBack, stats->GetBackground());
    CCCreature *namedCreature = sourceCreature;
    const ECString &name = *namedCreature->nameAttribute.GetValueAddress()->GetText();
    WriteString(appearanceRef, Gff4::FieldId::CharName, name);

    if (vecF0.size())
        SetOffset(appearanceRef, Gff4::FieldId::CharAbilities, file.WriteUIntList(vecF0.size(), &vecF0[0]));

    std::map<unsigned, int> &entries = tree.entries;
    if (tree.entries.size() > 0)
    {
        unsigned offset = file.AllocStructArray(abilityId, entries.size(), 0);
        SetOffset(appearanceRef, Gff4::FieldId::CharAttributes, offset);
        const unsigned &defaultId = tree.key;
        const int &defaultPoints = tree.defaultValue;
        AbilityMap::Iterator it = BeginAttributes(tree);
        FlatRef element;
        for (unsigned i = 0; TryGetAttributeElement(file, offset, entries, i, element); ++i)
        {
            SetDword(element, Gff4::FieldId::CharAttributeID, it.valid ? it.it->first : defaultId);
            SetDword(element, Gff4::FieldId::CharAttributePoints,
                     reinterpret_cast<const unsigned &>(it.valid ? it.it->second : defaultPoints));
            tree.Next(it);
        }
    }

    ECDynArray<float> portrait(0);
    portrait.push_back(GetPortraitLookUpDown());
    portrait.push_back(GetPortraitTurnLeftRight());
    portrait.push_back(GetPortraitCameraDistance());
    portrait.push_back(GetPortraitMoveLeftRight());
    portrait.push_back(GetPortraitMoveUpDown());
    portrait.push_back(GetPortraitBackground());
    portrait.push_back(GetPortraitExpression());
    SetOffset(appearanceRef, Gff4::FieldId::CharPortrait, file.AppendArray(portrait.size(), &portrait[0]));

    {
        int raceGender = GetHeroRaceGenderIndex();
        CharGenMorphConfig *config = CharGenMorphConfig::Get();
        ECDynArray<ECString> &presets = config->headPresets[raceGender];
        const ECString &preset = presets[static_cast<unsigned>(headPreset)];
        FlatRef root;
        WriteString(*file.GetRootRef(&root), Gff4::FieldId::CharHeadName, preset);
    }

    unsigned char *data;
    int size;
    file.BuildImage('  CP', &data, &size);
    FILE *output = _wfopen(path.c_str(), L"wb");
    if (output)
    {
        fwrite(data, 1, size, output);
        fclose(output);
    }
    WriteHeroStatsXml(this);
}

Multithreading::SynchSafePointer<GraphicsStructures::Morph> GUI::GUIPaperdoll::s_pendingHeadMorph(0);

// The exe shares this with other identical functions (0x005BDCF0).
void GUI::GUIPaperdoll::Command::Finish()
{
}

unsigned int GUI::GUIPaperdoll::GetEyeShapeCount()
{
    return 4;
}
