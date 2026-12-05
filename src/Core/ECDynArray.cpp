#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Achievement.h"
#include "CScriptEvent.h"
#include "SaveGame.h"
#include "AnimationEvent.h"
#include "AddInItem.h"
#include "AddInRecord.h"
#include "CCModule.h"
#include "ConversationRecord.h"
#include "CreatureProperty.h"
#include "CSAreaList.h"
#include "DADM/PacketBuffer.h"
#include "GameModePartyPicker.h"
#include "GameModeRequest.h"
#include "EC/Cutscene/Actor.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "Graphics/MaterialShader.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/HeadPreset.h"
#include "HttpManager.h"
#include "LockerDownloadRequest.h"
#include "LodManager.h"
#include "MapLocationConnection.h"
#include "MapTrailPoint.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialState.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/TaskQueue.h"
#include "Offer.h"
#include "Online/DatedRecord.h"
#include "CameraControllerExplore.h"
#include "PartyMemberRecord.h"
#include "TintBlock.h"
#include "PRCDownloadingContent.h"
#include "PrereqItem.h"
#include "Resources.h"
#include "RIMTreeManager.h"
#include "ScriptVariableTable.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"
#include "VfxManager.h"
#include "Animation/BlendNode.h"
#include "Animation/ClipContribution.h"
#include "Animation/ModelAnimation.h"
#include "Elem8.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/ExportValue.h"
#include "Math/Point4f.h"
#include "Multithreading/Thread.h"
#include "Renderer/FrameBufferFilter.h"
#include <utility>
#include "ECBase/ECDynArrayOps.h"

#include "AbilityInstance.h"
class Alert;
class ArmyInfo;
class CCVisualEffect;
class Command;
class SaveFileInfo;
class IconFloaty;
class MessageFloaty;
class OffscreenIndicatorFloaty;
class ActionBarFloaty;
class StatsFloaty;
class SoundEventInstance;
class DebugWorldSpaceTextFloaty;
class PartyTacticEntry;
class PRCOffer;
class CGameEffect;
class SubAction;
namespace EC
{
class ChunkViewer;
}
namespace Graphics
{
class MaterialBuilderTemp;
}
namespace GraphicsStructures
{
class Mesh;
class ObjectBlueprint;
class ObjectNodeCrust;
class StreamDataXMLBuilder;
class XMLBuilder;
} // namespace GraphicsStructures
namespace Multithreading
{
class Thread;
}
namespace Renderer
{
struct LightState;
}
namespace Physics
{
template <class T> class PhysicsNxActorVariableSet;
template <class T> class PhysicsNxClothVariableSet;
} // namespace Physics

using ECBase::ECDynArray;
using ECBase::ECString;
using Multithreading::TaskQueue;
using SmartData::Attribute;

typedef Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;
typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;
typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;
typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;
typedef std::pair<int, int> Resolution;
typedef std::pair<unsigned int, unsigned int> IdPair;
typedef VfxManager::KeptEffect VisualEffectEntry;
typedef std::pair<ECString, ECString> StringPair;
typedef GraphicsStructures::EmitterAttachmentShape AttachmentShape;
typedef GraphicsStructures::ExportValue ExportValue;

// The executable calls these VC8 vector members out of line.
template <> std::vector<Graphics::MaterialTextureDeclaration>::~vector();
template <>
std::vector<Graphics::MaterialTextureDeclaration> &std::vector<Graphics::MaterialTextureDeclaration>::operator=(
    const std::vector<Graphics::MaterialTextureDeclaration> &other);
template <>
std::vector<Attribute<TlkString> > &std::vector<Attribute<TlkString> >::operator=(
    const std::vector<Attribute<TlkString> > &other);
template <> std::vector<PrereqItem> &std::vector<PrereqItem>::operator=(const std::vector<PrereqItem> &other);
template <> void std::vector<Resources>::resize(size_type, Resources);
template <> void std::vector<unsigned int>::push_back(const unsigned int &value);
template <> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);
template <> bool std::operator==(const std::vector<Attribute<ECString> > &, const std::vector<Attribute<ECString> > &);
template <>
inline __declspec(noinline) short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x00401740 ECBase::ECDynArray<Multithreading::Thread* >::Back
template Multithreading::Thread *&ECBase::ECDynArray<Multithreading::Thread *>::Back();

// FUNCTION: 0x00474F50 ECBase::ECDynArray<Online::DatedRecord>::GetCount
template unsigned int ECBase::ECDynArray<Online::DatedRecord>::GetCount();

// FUNCTION: 0x00474F80 ECBase::ECDynArray<Achievement >::GetCount
template unsigned int ECBase::ECDynArray<Achievement>::GetCount();

// FUNCTION: 0x00474FB0 ECBase::ECDynArray<AddInRecord >::GetCount
template unsigned int ECBase::ECDynArray<AddInRecord>::GetCount();

// FUNCTION: 0x00479910 ECBase::ECDynArray<OnlineRec24 >::GetCount
template unsigned int ECBase::ECDynArray<OnlineRec24>::GetCount();

// FUNCTION: 0x00479930 ECBase::ECDynArray<AddInItem >::GetCount
template unsigned int ECBase::ECDynArray<AddInItem>::GetCount();

// FUNCTION: 0x00492B80 ECBase::ECDynArray<LockerDownloadRequest >::RemoveAt
template void ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt(unsigned int);

// FUNCTION: 0x00498490
template <> inline __declspec(noinline) void *ECBase::ECDynArray<Offer>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<Offer>::*const g_emit_Offer_At)(unsigned int) =
    &ECBase::ECDynArray<Offer>::At;

// FUNCTION: 0x004A25B0 ECBase::ECDynArray<AddInItem >::RemoveAt
template void ECBase::ECDynArray<AddInItem>::RemoveAt(unsigned int);

// FUNCTION: 0x004A6790
template <> void ECBase::ECDynArray<DADM::MessageEntry *>::Clear(bool release)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (release)
    {
        erase(begin(), end());
        std::vector<DADM::MessageEntry *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

// FUNCTION: 0x004A9840 ECBase::ECDynArray<PRCDownloadingContent* >::At
template void *ECBase::ECDynArray<PRCDownloadingContent *>::At(unsigned int);

// FUNCTION: 0x004A9870 ECBase::ECDynArray<PRCOffer* >::At
template void *ECBase::ECDynArray<PRCOffer *>::At(unsigned int);

// FUNCTION: 0x004AA9A0
template <> inline __declspec(noinline) const void *ECBase::ECDynArray<AddInItem>::At(unsigned int index) const
{
    const AddInItem *result;
    if (index < InlineSize())
    {
        if (!(index < InlineSize()))
            _invalid_parameter_noinfo();
        result = this->_Myfirst + index;
    }
    else
    {
        result = &s_default;
    }
    return result;
}
extern __declspec(selectany) const void *(ECBase::ECDynArray<AddInItem>::*const g_emit_AddInItem_ConstAt)(
    unsigned int) const = &ECBase::ECDynArray<AddInItem>::At;

// FUNCTION: 0x004BC4E0 ECBase::ECDynArray<Multithreading::TaskQueue*>::Back
template TaskQueue *&ECBase::ECDynArray<TaskQueue *>::Back();

// FUNCTION: 0x004C5B30 ECBase::ECDynArray<ECString >::Contains
template bool ECBase::ECDynArray<ECString>::Contains(const ECString &);

// FUNCTION: 0x004E7850
template <> inline __declspec(noinline) void *ECBase::ECDynArray<void *>::At(unsigned int index)
{
    if (index < InlineSize())
        return &CheckedAt(index);
    return &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<void *>::*const g_emit_VoidPtr_At)(unsigned int) =
    &ECBase::ECDynArray<void *>::At;

namespace ECBase
{
template <> ECDynArray<Math::VectorUA4f> &ECDynArray<Math::VectorUA4f>::Assign(const ECDynArray<Math::VectorUA4f> &);

template <>
__forceinline void ECDynArrayCopyAssign(ECDynArray<Math::VectorUA4f> &dst, const ECDynArray<Math::VectorUA4f> &src)
{
    dst.Assign(src);
}
} // namespace ECBase

// FUNCTION: 0x004F3720 ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray
template ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECDynArray &);

// FUNCTION: 0x004F3CE0 ECBase::ECDynArray<Math::VectorUA4f>::operator=
template ECBase::ECDynArray<Math::VectorUA4f> &ECBase::ECDynArray<Math::VectorUA4f>::operator=(const ECDynArray &);

// FUNCTION: 0x004FA180 ECBase::ECDynArray<Multithreading::SynchSafePointer<void>* >::Back
template Multithreading::SynchSafePointer<void> *&ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *>::Back();

// FUNCTION: 0x004FD940
template <> inline __declspec(noinline) void ECBase::ECDynArray<ShaderPointer>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<ShaderPointer>::*const g_emit_ShaderPointer_RemoveAt)(
    unsigned int) = &ECBase::ECDynArray<ShaderPointer>::RemoveAt;

// FUNCTION: 0x004FDFB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::ECDynArray
template ECBase::ECDynArray<ShaderPointer>::ECDynArray(unsigned int);

// FUNCTION: 0x00500A30 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration >::operator=
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration> &ECBase::ECDynArray<
    Graphics::MaterialTextureDeclaration>::operator=(const ECBase::ECDynArray<Graphics::MaterialTextureDeclaration> &);

// FUNCTION: 0x00500BB0 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration >::ECDynArray
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::ECDynArray(unsigned int);

// FUNCTION: 0x0050AD70 ECBase::ECDynArray<Graphics::MaterialBuilderTemp* >::At
template void *ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::At(unsigned int);

// FUNCTION: 0x0050B5A0 ECBase::ECDynArray<Graphics::MaterialBuilderTemp* >::Back
template Graphics::MaterialBuilderTemp *&ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::Back();

// FUNCTION: 0x005150C0 ECBase::ECDynArray<ECString >::InsertAt
template void ECBase::ECDynArray<ECString>::InsertAt(ECString const &, unsigned int);

// FUNCTION: 0x0051F550 ECBase::ECDynArray<ECString>::IndexOf
template int ECBase::ECDynArray<ECString>::IndexOf(const ECString &);

// FUNCTION: 0x0052E7E0 ECBase::ECDynArray<float >::At
template void *ECBase::ECDynArray<float>::At(unsigned int);

// FUNCTION: 0x00534B30
template <>
inline __declspec(noinline) void ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll(
    bool freeStorage)
{
    unsigned count = size();
    for (unsigned i = 0; i < count; ++i)
        delete std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *>::operator[](i);
    if (freeStorage)
    {
        clear();
        std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *> empty;
        empty.swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::*const g_emit_ModelGroupPtr_DeleteAll)(
    bool) = &ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll;

template ECDynArray<AttachmentShape>::ECDynArray(unsigned int);

// FUNCTION: 0x00541AA0 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape >::ResizeZeroFilled
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ResizeZeroFilled(unsigned int);

// FUNCTION: 0x00544C60 ECBase::ECDynArray<Animation::BlendNode>::At
template void *ECDynArray<Animation::BlendNode>::At(unsigned int);

// FUNCTION: 0x00544CB0 ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust* >::At
template void *ECBase::ECDynArray<GraphicsStructures::ObjectNodeCrust *>::At(unsigned int);

// FUNCTION: 0x00546850 ECBase::ECDynArray<ExportValue>::GetSize
template unsigned int ECDynArray<ExportValue>::GetSize();

// FUNCTION: 0x00546870 ECBase::ECDynArray<ScriptVariable >::GetSize
template unsigned int ECBase::ECDynArray<ScriptVariable>::GetSize();

// FUNCTION: 0x005484F0 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::Begin
template GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::Begin();

// FUNCTION: 0x00548540 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule >::End
template GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::End();

// FUNCTION: 0x00548C40 ECBase::ECDynArray::GetRange
template void ECBase::ECDynArray<VisualEffectEntry>::GetRange(VisualEffectEntry **, VisualEffectEntry **);

// FUNCTION: 0x00549A00 ECBase::ECDynArray<Animation::BlendNode>::Back
template Animation::BlendNode &ECDynArray<Animation::BlendNode>::Back();

// FUNCTION: 0x0054C960 ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C9E0 ECBase::ECDynArray<Animation::BlendNode >::ECDynArray
template ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int);

// FUNCTION: 0x0054CAB0 ECBase::ECDynArray<Animation::ClipContribution >::ECDynArray
template ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int);

// FUNCTION: 0x005567E0
template <> inline __declspec(noinline) void ECBase::ECDynArray<float>::Clear(bool release)
{
    if (release)
    {
        erase(begin(), end());
        std::vector<float>().swap(*this);
        return;
    }
    if (!empty())
    {
        resize(0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<float>::*const g_emit_Float_Clear)(bool) =
    &ECBase::ECDynArray<float>::Clear;

// FUNCTION: 0x00567D10 ECBase::ECDynArray<GraphicsStructures::ModelExport >::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::ModelExport>::ECDynArray(unsigned int);

// FUNCTION: 0x005683F0
template <> inline __declspec(noinline) void ECBase::ECDynArray<BlueprintPointer>::Clear()
{
    this->erase(this->begin(), this->end());
}
extern __declspec(selectany) void (ECBase::ECDynArray<BlueprintPointer>::*const g_emit_BlueprintPointer_Clear0)() =
    &ECBase::ECDynArray<BlueprintPointer>::Clear;

// FUNCTION: 0x00568430 std::vector<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::operator=
template std::vector<BlueprintPointer> &std::vector<BlueprintPointer>::operator=(const std::vector<BlueprintPointer> &);

// FUNCTION: 0x00568570 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Assign
template <>
inline __declspec(noinline) ECBase::ECDynArray<BlueprintPointer> &ECBase::ECDynArray<BlueprintPointer>::Assign(
    const ECDynArray &other)
{
    std::vector<BlueprintPointer>::operator=(other);
    return *this;
}
extern __declspec(selectany) ECBase::ECDynArray<BlueprintPointer> &(
    ECBase::ECDynArray<BlueprintPointer>::*const g_emit_BlueprintPointer_Assign)(
    const ECBase::ECDynArray<BlueprintPointer> &) = &ECBase::ECDynArray<BlueprintPointer>::Assign;

// FUNCTION: 0x00573280 ECBase::ECDynArray<Renderer::LightState* >::At
template void *ECBase::ECDynArray<Renderer::LightState *>::At(unsigned int);

// FUNCTION: 0x00574CB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh>>::Back
template MeshPointer &ECBase::ECDynArray<MeshPointer>::Back();

// FUNCTION: 0x0057F980 ECBase::ECDynArray<GraphicsStructures::XMLBuilder* >::At
template void *ECBase::ECDynArray<GraphicsStructures::XMLBuilder *>::At(unsigned int);

// FUNCTION: 0x00587ED0 ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder* >::At
template void *ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::At(unsigned int);

// FUNCTION: 0x005B74E0 ECBase::ECDynArray<int >::At
template void *ECBase::ECDynArray<int>::At(unsigned int);

// FUNCTION: 0x005B81E0 ECBase::ECDynArray<std::pair<ECBase::ECString,ECBase::ECString> >::RemoveAt
template void ECBase::ECDynArray<StringPair>::RemoveAt(unsigned int);

// FUNCTION: 0x005C1770 ECBase::ECDynArray<unsigned int >::At
template void *ECBase::ECDynArray<unsigned int>::At(unsigned int);

// FUNCTION: 0x005C8CB0 ECBase::ECDynArray<EC::ChunkViewer* >::At
template void *ECBase::ECDynArray<EC::ChunkViewer *>::At(unsigned int);

// FUNCTION: 0x005D2480 ECBase::ECDynArray<int >::GetRange
template void ECBase::ECDynArray<int>::GetRange(int **, int **);

// FUNCTION: 0x005D6390 ECBase::ECDynArray<SaveGame::AddInNames >::At
template void *ECBase::ECDynArray<SaveGame::AddInNames>::At(unsigned int);

// FUNCTION: 0x005DD830 ECBase::ECDynArray<Attribute<int> >::GetAt
template void *ECBase::ECDynArray<Attribute<int> >::GetAt(unsigned int);

// FUNCTION: 0x005DD870 ECBase::ECDynArray<Attribute<ECString> >::GetAt
template void *ECBase::ECDynArray<Attribute<ECString> >::GetAt(unsigned int);

// FUNCTION: 0x005DDB60 ECBase::ECDynArray<SmartData::SmartObject* >::At
template void *ECBase::ECDynArray<SmartData::SmartObject *>::At(unsigned int);

// FUNCTION: 0x005E01B0 ECBase::ECDynArray<Attribute<ECString> >::operator==
template bool ECBase::ECDynArray<Attribute<ECString> >::operator==(const ECBase::ECDynArray<Attribute<ECString> > &);

// FUNCTION: 0x005E0230 ECBase::ECDynArray<Attribute<ECString> >::operator!=
template bool ECBase::ECDynArray<Attribute<ECString> >::operator!=(const ECBase::ECDynArray<Attribute<ECString> > &);

// FUNCTION: 0x005E06A0
template <> inline __declspec(noinline) void *ECBase::ECDynArray<Attribute<int> >::At(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<Attribute<int> >::*const g_emit_AttrInt_At)(unsigned int) =
    &ECBase::ECDynArray<Attribute<int> >::At;

// FUNCTION: 0x005E0800 std::operator==<SmartData::Attribute<int>>
// FUNCTION: 0x005E0890 ECBase::ECDynArray<Attribute<int> >::operator==
template bool ECBase::ECDynArray<Attribute<int> >::operator==(const ECBase::ECDynArray<Attribute<int> > &);

// FUNCTION: 0x005E0F00 ECBase::ECDynArray<Attribute<ECString> >::operator=
template ECBase::ECDynArray<Attribute<ECString> > &ECBase::ECDynArray<Attribute<ECString> >::operator=(
    const ECBase::ECDynArray<Attribute<ECString> > &);

// FUNCTION: 0x005E1070 std::vector<Attribute<ECString> >::resize
template __declspec(noinline) void std::vector<Attribute<ECString> >::resize(size_type);

// FUNCTION: 0x005E1310 ECBase::ECDynArray<Attribute<ECString> >::ECDynArray
template ECBase::ECDynArray<Attribute<ECString> >::ECDynArray(const ECBase::ECDynArray<Attribute<ECString> > &);

// FUNCTION: 0x005E34E0 ECBase::ECDynArray<Attribute<int> >::ECDynArray
template ECBase::ECDynArray<Attribute<int> >::ECDynArray(const ECBase::ECDynArray<Attribute<int> > &);

// FUNCTION: 0x005E3540 ECBase::ECDynArray<Attribute<int> >::operator=
template ECBase::ECDynArray<Attribute<int> > &ECBase::ECDynArray<Attribute<int> >::operator=(
    const ECBase::ECDynArray<Attribute<int> > &);

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Attribute<ECString> > &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase
// FUNCTION: 0x005E3560 ECBase::ECDynArray<Attribute<ECString> >::ECDynArray
template ECBase::ECDynArray<Attribute<ECString> >::ECDynArray(unsigned int);

// FUNCTION: 0x005E35D0
template <> inline __declspec(noinline) void ECBase::ECDynArray<Attribute<ECString> >::Clear(bool release)
{
    if (release)
    {
        clear();
        std::vector<Attribute<ECString> >().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<Attribute<ECString> >::*const g_emit_AttrECString_Clear)(bool) =
    &ECBase::ECDynArray<Attribute<ECString> >::Clear;

// FUNCTION: 0x005E36C0 ECBase::ECDynArray<std::pair<int,int>>::ECDynArray
template ECBase::ECDynArray<Resolution>::ECDynArray(unsigned int);

// FUNCTION: 0x005E3D00 ECBase::ECDynArray<Attribute<int> >::ECDynArray
template ECBase::ECDynArray<Attribute<int> >::ECDynArray(unsigned int);

// FUNCTION: 0x005E3D80 ECBase::ECDynArray<Attribute<int> >::Clear
template void ECBase::ECDynArray<Attribute<int> >::Clear(bool);

// FUNCTION: 0x005FE590 ECBase::ECDynArray<CSAreaList::Entry>::At
template void *ECBase::ECDynArray<CSAreaList::Entry>::At(unsigned int);

// FUNCTION: 0x005FE5E0 ECBase::ECDynArray<TagIndexEntry >::At
template void *ECBase::ECDynArray<TagIndexEntry>::At(unsigned int);

// FUNCTION: 0x005FFEF0 ECBase::ECDynArray<TagIndexEntry >::RemoveAt
template void ECBase::ECDynArray<TagIndexEntry>::RemoveAt(unsigned int);

// FUNCTION: 0x00601B10 ECBase::ECDynArray<TagIndexEntry >::InsertAt
template void ECBase::ECDynArray<TagIndexEntry>::InsertAt(TagIndexEntry const &, unsigned int);

// FUNCTION: 0x0060F0D0 ECBase::ECDynArray<int >::Back
template int &ECBase::ECDynArray<int>::Back();

extern __declspec(selectany) unsigned int &(ECDynArray<unsigned int>::*const g_chunkRecordAccessor)(unsigned int) =
    &ECDynArray<unsigned int>::operator[];

// FUNCTION: 0x00616D90 ECBase::ECDynArray<ECString >::RemoveAt
template void ECBase::ECDynArray<ECString>::RemoveAt(unsigned int);

// FUNCTION: 0x00618800 ECBase::ECDynArray<LodManager::DistanceEntry>::Clear
template void ECBase::ECDynArray<LodManager::DistanceEntry>::Clear(bool);

// FUNCTION: 0x00621FC0 ECBase::ECDynArray<GUI::GUIScreenshotInfo* >::At
template void *ECBase::ECDynArray<GUI::GUIScreenshotInfo *>::At(unsigned int);

// FUNCTION: 0x00627DA0 ECBase::ECDynArray<Alert* >::At
template void *ECBase::ECDynArray<Alert *>::At(unsigned int);

// FUNCTION: 0x006285F0 ECBase::ECDynArray<unsigned int >::Back
template unsigned int &ECBase::ECDynArray<unsigned int>::Back();

// FUNCTION: 0x0062A150 ECBase::ECDynArray<std::pair<unsigned int,unsigned int> >::IsEmpty
template bool ECBase::ECDynArray<IdPair>::IsEmpty();

// FUNCTION: 0x00640330 ECBase::ECDynArray<GameModeRequest>::IsEmpty
template bool ECBase::ECDynArray<GameModeRequest>::IsEmpty();

// FUNCTION: 0x00795B40 ECBase::ECDynArray<unsigned short>::IsEmpty
template bool ECBase::ECDynArray<unsigned short>::IsEmpty();

namespace
{
class IdPairMatches
{
  public:
    __forceinline explicit IdPairMatches(const IdPair &value) : value(value)
    {
    }
    __forceinline bool operator()(const IdPair &entry) const
    {
        return entry.second == value.second && entry.first == value.first;
    }

  private:
    const IdPair &value;
};
} // namespace

// FUNCTION: 0x0062B0C0
template <> inline __declspec(noinline) bool ECBase::ECDynArray<IdPair>::Contains(const IdPair &value)
{
    return std::find_if(begin(), end(), IdPairMatches(value)) != end();
}
extern __declspec(selectany) bool (ECBase::ECDynArray<IdPair>::*const g_emit_IdPair_Contains)(const IdPair &) =
    &ECBase::ECDynArray<IdPair>::Contains;

// FUNCTION: 0x0062B140
template <> inline __declspec(noinline) int ECBase::ECDynArray<IdPair>::IndexOf(const IdPair &value)
{
    std::vector<IdPair>::iterator it = std::find_if(begin(), end(), IdPairMatches(value));
    if (it == end())
    {
        return -1;
    }
    return it - begin();
}
extern __declspec(selectany) int (ECBase::ECDynArray<IdPair>::*const g_emit_IdPair_IndexOf)(const IdPair &) =
    &ECBase::ECDynArray<IdPair>::IndexOf;

// FUNCTION: 0x0062CD70 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::ECDynArray
template ECBase::ECDynArray<AbilityAttribute>::ECDynArray(const ECBase::ECDynArray<AbilityAttribute> &);

// FUNCTION: 0x0062CDD0 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::operator=
template ECBase::ECDynArray<AbilityAttribute> &ECBase::ECDynArray<AbilityAttribute>::operator=(
    const ECBase::ECDynArray<AbilityAttribute> &);

// FUNCTION: 0x0062D0E0 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::ECDynArray
template ECBase::ECDynArray<AbilityAttribute>::ECDynArray(unsigned int);

// FUNCTION: 0x0062D160 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::Resize
template void ECBase::ECDynArray<AbilityAttribute>::Resize(unsigned int);

// FUNCTION: 0x0062F560 ECBase::ECDynArray<CCCreature* >::operator[]
template __declspec(noinline) CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);

// FUNCTION: 0x0062F680 ECBase::ECDynArray<CCItem* >::At
template void *ECBase::ECDynArray<CCItem *>::At(unsigned int);

// FUNCTION: 0x006336A0 std::operator==<SmartData::Attribute<bool>>
// FUNCTION: 0x00633730 ECBase::ECDynArray<Attribute<bool> >::operator==
template bool ECBase::ECDynArray<Attribute<bool> >::operator==(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633750 ECBase::ECDynArray<Attribute<bool> >::operator!=
template bool ECBase::ECDynArray<Attribute<bool> >::operator!=(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633D90 ECBase::ECDynArray<Attribute<bool> >::ECDynArray
template ECBase::ECDynArray<Attribute<bool> >::ECDynArray(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633DF0 ECBase::ECDynArray<Attribute<bool> >::operator=
template ECBase::ECDynArray<Attribute<bool> > &ECBase::ECDynArray<Attribute<bool> >::operator=(
    const ECBase::ECDynArray<Attribute<bool> > &);

// SoundEmitter's instance list uses the executable's folded Clear for 4-byte
// elements.
// FUNCTION: 0x00634F20
template <> inline __declspec(noinline) void ECDynArray<SoundEventInstance *>::Clear(bool freeMemory)
{
    if (freeMemory)
    {
        clear();
        std::vector<SoundEventInstance *>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}
extern __declspec(selectany) void (ECDynArray<SoundEventInstance *>::*const g_emit_SoundEventInstancePtr_Clear)(bool) =
    &ECDynArray<SoundEventInstance *>::Clear;

// FUNCTION: 0x00635100 ECBase::ECDynArray<Attribute<bool> >::ECDynArray
template ECBase::ECDynArray<Attribute<bool> >::ECDynArray(unsigned int);

// FUNCTION: 0x00635180 ECBase::ECDynArray<Attribute<bool> >::Resize
template void ECBase::ECDynArray<Attribute<bool> >::Resize(unsigned int);

// FUNCTION: 0x006352C0 ECBase::ECDynArray<PartyMemberRecord *>::DeleteAll
template void ECBase::ECDynArray<PartyMemberRecord *>::DeleteAll(bool);
template void ECBase::ECDynArray<ActivePartyMember *>::DeleteAll(bool);

// FUNCTION: 0x0063C140 ECBase::ECDynArray<StatsFloaty* >::operator[]
template __declspec(noinline) StatsFloaty *&ECBase::ECDynArray<StatsFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C170 ECBase::ECDynArray<MessageFloaty* >::operator[]
template __declspec(noinline) MessageFloaty *&ECBase::ECDynArray<MessageFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C1A0 ECBase::ECDynArray<IconFloaty* >::operator[]
template __declspec(noinline) IconFloaty *&ECBase::ECDynArray<IconFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C1D0 ECBase::ECDynArray<ActionBarFloaty* >::operator[]
template __declspec(noinline) ActionBarFloaty *&ECBase::ECDynArray<ActionBarFloaty *>::operator[](unsigned int);

// FUNCTION: 0x0063C200 ECBase::ECDynArray<OffscreenIndicatorFloaty* >::operator[]
template __declspec(noinline) OffscreenIndicatorFloaty *&ECBase::ECDynArray<OffscreenIndicatorFloaty *>::operator[](
    unsigned int);

// FUNCTION: 0x0063C230 ECBase::ECDynArray<DebugWorldSpaceTextFloaty* >::operator[]
template __declspec(noinline) DebugWorldSpaceTextFloaty *&ECBase::ECDynArray<DebugWorldSpaceTextFloaty *>::operator[](
    unsigned int);

// FUNCTION: 0x0063C4B0 ECBase::ECDynArray<unsigned int >::IndexOf
template int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &);

// FUNCTION: 0x00641220 ECBase::ECDynArray<GameModeRequest >::InsertAt
template void ECBase::ECDynArray<GameModeRequest>::InsertAt(GameModeRequest const &, unsigned int);

// FUNCTION: 0x00648F90 ECBase::ECDynArray<Math::CollisionOutputParameter>::Reserve
template void ECBase::ECDynArray<Math::CollisionOutputParameter>::Reserve(unsigned int);

// FUNCTION: 0x00666EE0 ECBase::ECDynArray<Command* >::At
template void *ECBase::ECDynArray<Command *>::At(unsigned int);

// FUNCTION: 0x0068F840 ECBase::ECDynArray<GUI::GUIScreenshotInfo *>::DestroyAll
template void ECBase::ECDynArray<GUI::GUIScreenshotInfo *>::DestroyAll(char);

// FUNCTION: 0x006968B0 ECBase::ECDynArray<CCVisualEffect* >::At
template void *ECBase::ECDynArray<CCVisualEffect *>::At(unsigned int);

// FUNCTION: 0x00699560
template <> inline __declspec(noinline) void ECDynArray<AnimationEvent *>::DeleteAll(bool release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        AnimationEvent *event = ElementAt(i);
        if (event != 0)
        {
            delete event;
        }
    }
    if (release)
    {
        clear();
        std::vector<AnimationEvent *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECDynArray<AnimationEvent *>::*const g_emit_AnimationEventPtr_DeleteAll)(bool) =
    &ECDynArray<AnimationEvent *>::DeleteAll;

// FUNCTION: 0x0069BD60 ECBase::ECDynArray<CScriptEvent::ResourceName >::GetOrDefault
template CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(unsigned int);

// FUNCTION: 0x006A4830 ECBase::ECDynArray<CGameEffect* >::At
template void *ECBase::ECDynArray<CGameEffect *>::At(unsigned int);

// FUNCTION: 0x006B0240 std::operator==<SmartData::Attribute<short>>
// FUNCTION: 0x006B02D0 ECBase::ECDynArray<Attribute<short> >::operator==
template bool ECBase::ECDynArray<Attribute<short> >::operator==(const ECBase::ECDynArray<Attribute<short> > &);

// FUNCTION: 0x006B02F0 ECBase::ECDynArray<Attribute<short> >::operator!=
template bool ECBase::ECDynArray<Attribute<short> >::operator!=(const ECBase::ECDynArray<Attribute<short> > &);

// FUNCTION: 0x006B1030 ECBase::ECDynArray<Attribute<short> >::ECDynArray
template ECBase::ECDynArray<Attribute<short> >::ECDynArray(const ECBase::ECDynArray<Attribute<short> > &);

// FUNCTION: 0x006B1090 ECBase::ECDynArray<Attribute<short> >::operator=
template ECBase::ECDynArray<Attribute<short> > &ECBase::ECDynArray<Attribute<short> >::operator=(
    const ECBase::ECDynArray<Attribute<short> > &);

// FUNCTION: 0x006B3E80 ECBase::ECDynArray<Attribute<short> >::ECDynArray
template ECBase::ECDynArray<Attribute<short> >::ECDynArray(unsigned int);

// FUNCTION: 0x006B3F00 ECBase::ECDynArray<TintBlock>::ECDynArray
template ECBase::ECDynArray<TintBlock>::ECDynArray(unsigned int);

// FUNCTION: 0x006CB950 ECBase::ECDynArray<SaveFileInfo* >::At
template void *ECBase::ECDynArray<SaveFileInfo *>::At(unsigned int);

// FUNCTION: 0x006CE860
template <>
inline __declspec(noinline) void ECBase::ECDynArray<void *>::InsertAt(void *const &value, unsigned int index)
{
    if (index < InlineSize())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<void *>::*const g_emit_VoidPtr_InsertAt)(
    void *const &, unsigned int) = &ECBase::ECDynArray<void *>::InsertAt;

// FUNCTION: 0x006EF030 ECBase::ECDynArray<ConversationRecord *>::GetLast
template ConversationRecord **ECBase::ECDynArray<ConversationRecord *>::GetLast();

// FUNCTION: 0x006F0F30 std::operator==<SmartData::Attribute<TlkString>>
// FUNCTION: 0x006F0FE0 ECBase::ECDynArray<Attribute<TlkString> >::operator==
template bool ECBase::ECDynArray<Attribute<TlkString> >::operator==(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F1000 ECBase::ECDynArray<Attribute<TlkString> >::operator!=
template bool ECBase::ECDynArray<Attribute<TlkString> >::operator!=(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F11F0 ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray
template ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F1250 ECBase::ECDynArray<Attribute<TlkString> >::operator=
template ECBase::ECDynArray<Attribute<TlkString> > &ECBase::ECDynArray<Attribute<TlkString> >::operator=(
    const ECBase::ECDynArray<Attribute<TlkString> > &);

namespace SmartData
{
// Defined out of line in src/Data/Attribute.cpp (0x006EB390, 152 bytes).
template <> Attribute<TlkString>::Attribute(const Attribute &);
// Memberwise assignment (0x006ED4B0); visible inline here so _Copy_opt (0x006ED520)
// inlines it and unchecked_copy (0x006EF3C0) / vector::erase (0x006EFF60) match the exe.
template <> inline Attribute<TlkString> &Attribute<TlkString>::operator=(const Attribute &other)
{
    const TlkString *value = &other ? &other.value : 0;
    value->CopyTo(&this->value);
    const ObserverNotification *notification = &other ? &other : 0;
    observers = notification->observers;
    return *this;
}
} // namespace SmartData

// FUNCTION: 0x006F12C0
template <> inline __declspec(noinline) void ECBase::ECDynArray<Attribute<TlkString> >::Resize(unsigned int count)
{
    resize(count, LocString());
}
extern __declspec(selectany) void (ECBase::ECDynArray<Attribute<TlkString> >::*const g_emit_AttrTlkString_Resize)(
    unsigned int) = &ECBase::ECDynArray<Attribute<TlkString> >::Resize;

// FUNCTION: 0x006FC420 ECBase::ECDynArray<ArmyInfo* >::operator[]
template __declspec(noinline) ArmyInfo *&ECBase::ECDynArray<ArmyInfo *>::operator[](unsigned int);

// FUNCTION: 0x00703410 ECBase::ECDynArray<ScriptVariable >::Back
template ScriptVariable &ECBase::ECDynArray<ScriptVariable>::Back();

// FUNCTION: 0x0071D580
template <> inline __declspec(noinline) void ECBase::ECDynArray<void *>::SwapRemoveAt(unsigned int index)
{
    if (RawFirst() && index < InlineSize())
    {
        void *&last = *(end() - 1);
        *(begin() + index) = last;
        resize(InlineSize() - 1, 0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<void *>::*const g_emit_VoidPtr_SwapRemoveAt)(unsigned int) =
    &ECBase::ECDynArray<void *>::SwapRemoveAt;

// FUNCTION: 0x00721940 ECBase::ECDynArray<Attribute<bool> >::Clear
template void ECBase::ECDynArray<Attribute<bool> >::Clear(bool);

// FUNCTION: 0x0072BC30 ECBase::ECDynArray<void *>::operator=
template ECBase::ECDynArray<void *> &ECBase::ECDynArray<void *>::operator=(const ECBase::ECDynArray<void *> &);

// FUNCTION: 0x0073C620 ECBase::ECDynArray<SubAction* >::GetAt
template void *ECBase::ECDynArray<SubAction *>::GetAt(unsigned int);

// FUNCTION: 0x0075D700 ECBase::ECDynArray<Resources >::Clear
template void ECBase::ECDynArray<Resources>::Clear(bool);

// FUNCTION: 0x00765BF0 ECBase::ECDynArray<GameModePartyPicker::StageEntry >::operator[]
template __declspec(noinline) GameModePartyPicker::StageEntry &ECBase::ECDynArray<
    GameModePartyPicker::StageEntry>::operator[](unsigned int);

// FUNCTION: 0x0076A2A0 ECBase::ECDynArray<Attribute<int> >::operator!=
template bool ECBase::ECDynArray<Attribute<int> >::operator!=(const ECBase::ECDynArray<Attribute<int> > &);

// FUNCTION: 0x0076A8D0 ECBase::ECDynArray<Attribute<unsigned int> >::operator=
template ECBase::ECDynArray<Attribute<unsigned int> > &ECBase::ECDynArray<Attribute<unsigned int> >::operator=(
    const ECBase::ECDynArray<Attribute<unsigned int> > &);

// FUNCTION: 0x0076B450 ECBase::ECDynArray<GameModePartyPicker::StageEntry >::Clear
template void ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Clear(bool);

// FUNCTION: 0x0076B540
template <> inline __declspec(noinline) int ECBase::ECDynArray<unsigned int>::FindOrAppend(const unsigned int &value)
{
    int index = IndexOf(value);
    if (index != -1)
    {
        return index;
    }
    int result = this->RawFirst() == 0 ? 0 : (int)(this->RawLast() - this->RawFirst());
    this->push_back(value);
    return result;
}
extern __declspec(selectany) int (ECBase::ECDynArray<unsigned int>::*const g_emit_UInt_FindOrAppend)(
    const unsigned int &) = &ECBase::ECDynArray<unsigned int>::FindOrAppend;

// FUNCTION: 0x0076B590 ECBase::ECDynArray<Attribute<unsigned int> >::ECDynArray
template ECBase::ECDynArray<Attribute<unsigned int> >::ECDynArray(unsigned int);

// FUNCTION: 0x0076B610 ECBase::ECDynArray<Attribute<unsigned int> >::Clear
template void ECBase::ECDynArray<Attribute<unsigned int> >::Clear(bool);

// FUNCTION: 0x00796940 ECBase::ECDynArray<CreatureProperty *>::DeleteAllVirtual
template void ECBase::ECDynArray<CreatureProperty *>::DeleteAllVirtual(unsigned char);

// FUNCTION: 0x0079D530 ECBase::ECDynArray<VfxManager::KeptEffect>::At
template void *ECBase::ECDynArray<VisualEffectEntry>::At(unsigned int);

// FUNCTION: 0x0079DE70 ECBase::ECDynArray<VfxManager::KeptEffect>::Reserve
template void ECBase::ECDynArray<VisualEffectEntry>::Reserve(unsigned int);

// FUNCTION: 0x0079DEA0 ECBase::ECDynArray<VfxManager::KeptEffect>::ECDynArray
template ECBase::ECDynArray<VisualEffectEntry>::ECDynArray(unsigned int);

// FUNCTION: 0x0079E110 ECBase::ECDynArray<VfxManager::KeptEffect>::Clear
template void ECBase::ECDynArray<VisualEffectEntry>::Clear(bool);

// FUNCTION: 0x007AC440 ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry*> >::At
template void *ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry *> >::At(unsigned int);

// FUNCTION: 0x007AF0A0 ECBase::ECDynArray<Attribute<int> >::Resize
template void ECBase::ECDynArray<Attribute<int> >::Resize(unsigned int);

// These four share one executable body (0x0057AB20): an index check, then the element's erase.
// FUNCTION: 0x0057AB20
template <>
inline __declspec(noinline) void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::RemoveAt(
    unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}
extern __declspec(selectany) void (
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::*const g_emit_MaterialPtr_RemoveAt)(
    unsigned int) = &ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::RemoveAt;

template <>
inline __declspec(noinline) void ECBase::ECDynArray<
    Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}
extern
    __declspec(selectany) void (ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::*const
                                    g_emit_MaterialStatePtr_RemoveAt)(unsigned int) =
        &ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt;

template void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::VectorEraseAt(
    unsigned int);

template void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::VectorEraseAt(
    unsigned int);

// FUNCTION: 0x00807AE0
template <>
inline __declspec(noinline) void ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}
extern
    __declspec(selectany) void (ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::*const g_emit_ModelWeight_RemoveAt)(
        unsigned int) = &ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::RemoveAt;

// FUNCTION: 0x007B2780 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight >::At
template void *ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At(unsigned int);

// FUNCTION: 0x007B27F0 ECBase::ECDynArray<Attribute<float> >::At
template void *ECBase::ECDynArray<Attribute<float> >::At(unsigned int);

// FUNCTION: 0x007B2830 ECBase::ECDynArray<GUI::GUIPaperdoll::CharData* >::At
template void *ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>::At(unsigned int);

// FUNCTION: 0x007B68C0 std::operator==<SmartData::Attribute<float>>
// FUNCTION: 0x007B6950 ECBase::ECDynArray<Attribute<float> >::operator==
template bool ECBase::ECDynArray<Attribute<float> >::operator==(const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B6970 ECBase::ECDynArray<Attribute<float> >::operator!=
template bool ECBase::ECDynArray<Attribute<float> >::operator!=(const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B6F20 ECBase::ECDynArray<Attribute<float> >::operator=
template ECBase::ECDynArray<Attribute<float> > &ECBase::ECDynArray<Attribute<float> >::operator=(
    const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B7440 ECBase::ECDynArray<Multithreading::Thread *>::DeleteAllVirtual
template void ECDynArray<Multithreading::Thread *>::DeleteAllVirtual(unsigned char);

// FUNCTION: 0x007CEE30 ECBase::ECDynArray<EC::Cutscene::Actor::Action* >::At
template void *ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::At(unsigned int);

// FUNCTION: 0x007D55F0 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord >::RemoveAt
template void ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::RemoveAt(unsigned int);

// FUNCTION: 0x007D7AC0 ECBase::ECDynArray<Resources>::SwapRemoveAt
template void ECBase::ECDynArray<Resources>::SwapRemoveAt(unsigned int);

// FUNCTION: 0x007F6950 ECBase::ECDynArray<MapLocationConnection >::operator[]
template __declspec(noinline) MapLocationConnection &ECBase::ECDynArray<MapLocationConnection>::operator[](
    unsigned int);

// FUNCTION: 0x0080D430 ECBase::ECDynArray<MapTrailPoint >::At
template void *ECBase::ECDynArray<MapTrailPoint>::At(unsigned int);

// FrameBufferStage deletes its filters through this folded pointer-array
// implementation.
// FUNCTION: 0x0081EEB0
template <> inline __declspec(noinline) void ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll(bool release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        Renderer::FrameBufferFilter *filter = ElementAt(i);
        if (filter != 0)
        {
            delete filter;
        }
    }
    if (release)
    {
        clear();
        std::vector<Renderer::FrameBufferFilter *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECDynArray<Renderer::FrameBufferFilter *>::*const g_emit_FBFilterPtr_DeleteAll)(
    bool) = &ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll;

// FUNCTION: 0x008227D0 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34> *>::At(unsigned int);

// FUNCTION: 0x00822800 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat> *>::At(unsigned int);

// FUNCTION: 0x00822830 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3> *>::At(unsigned int);

// FUNCTION: 0x00822860 ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float> *>::At(unsigned int);

// FUNCTION: 0x008663A0 ECBase::ECDynArray<unsigned int >::VectorContains
template bool ECBase::ECDynArray<unsigned int>::VectorContains(const unsigned int &);

// FUNCTION: 0x0086B9A0 ECBase::ECDynArray<int>::Clear
template void ECBase::ECDynArray<int>::Clear(bool);

// FUNCTION: 0x00A2DA80 ECBase::ECDynArray<char >::At
template void *ECBase::ECDynArray<char>::At(unsigned int);

// the script string array's (ScriptArray::StringArray; ReadArrayElement's string case calls it)
// FUNCTION: 0x00A2DAB0 ECBase::ECDynArray<std::basic_string<wchar_t>*>::At
template void *ECBase::ECDynArray<ECBase::PoolString *>::At(unsigned int);

// FUNCTION: 0x00A2E710
template <> inline __declspec(noinline) void ECBase::ECDynArray<ECString *>::DeleteAll(bool release)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (release)
    {
        clear();
        std::vector<ECString *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<ECString *>::*const g_emit_ECStringPtr_DeleteAll)(bool) =
    &ECBase::ECDynArray<ECString *>::DeleteAll;

// FUNCTION: 0x00A2F130 ECBase::ECDynArray<Resources>::Clear
template void ECBase::ECDynArray<Resources>::Clear();

template <>
inline Vector3 *__cdecl std::_Copy_opt<Vector3 *, Vector3 *, std::forward_iterator_tag>(
    Vector3 *_First, Vector3 *_Last, Vector3 *_Dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
    {
        _Dest->x = _First->x;
        _Dest->y = _First->y;
        _Dest->z = _First->z;
    }
    return _Dest;
}

// FUNCTION: 0x00A47520 ECBase::ECDynArray<Vector3 >::At
template void *ECBase::ECDynArray<Vector3>::At(unsigned int);

// FUNCTION: 0x00A478E0 ECBase::ECDynArray<Vector3 >::RemoveAt
template void ECBase::ECDynArray<Vector3>::RemoveAt(unsigned int);

// FUNCTION: 0x00A480A0 ECBase::ECDynArray<Vector3 >::InsertAt
template void ECBase::ECDynArray<Vector3>::InsertAt(Vector3 const &, unsigned int);

// FUNCTION: 0x00A59860
template <> inline __declspec(noinline) void ECBase::ECDynArray<RIMTree *>::DeleteAll(bool release)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (release)
    {
        clear();
        std::vector<RIMTree *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<RIMTree *>::*const g_emit_RIMTreePtr_DeleteAll)(bool) =
    &ECBase::ECDynArray<RIMTree *>::DeleteAll;

// FUNCTION: 0x00617B30 ECBase::ECDynArray<LodManager::DistanceEntry>::RemoveRange
template void ECBase::ECDynArray<LodManager::DistanceEntry>::RemoveRange(unsigned int, unsigned int);

// FUNCTION: 0x00A479A0 ECBase::ECDynArray<Vector3>::RemoveRange
template void ECBase::ECDynArray<Vector3>::RemoveRange(unsigned int, unsigned int);

// FUNCTION: 0x005419A0 ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C8A0 ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray(unsigned int);

// The executable's folded Clear for 4-byte elements (one body shared by the
// ECDynArray<int>, <unsigned int> and <void *> callers).
// FUNCTION: 0x005198D0 ECBase::ECDynArray<unsigned long>::Clear
template void ECBase::ECDynArray<unsigned long>::Clear(bool);

// FUNCTION: 0x0054B380 ECBase::ECDynArray<ECString>::FindOrAppend
template int ECBase::ECDynArray<ECString>::FindOrAppend(const ECString &);

// FUNCTION: 0x00A2DAE0
template <> inline __declspec(noinline) void *ECBase::ECDynArray<ECBase::ECString *>::At(unsigned int index)
{
    if (index < size())
        return &ElementAt(index);
    return &s_default2;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<ECBase::ECString *>::*const g_emit_ECStringPtr_At)(
    unsigned int) = &ECBase::ECDynArray<ECBase::ECString *>::At;

// The assignment at 0x0072BB00 copies four-byte object IDs.
typedef std::vector<unsigned int> ObjectIdVector;
// FUNCTION: 0x0072BB00 std::vector<unsigned int>::operator=
template __declspec(noinline) ObjectIdVector &ObjectIdVector::operator=(const ObjectIdVector &);

// FUNCTION: 0x0053B060 ECBase::ECDynArray<unsigned int>::ECDynArray
template ECBase::ECDynArray<unsigned int>::ECDynArray(const ECDynArray &);

// From src/Core/0x0054C810_ECBase_ECDynArray_ECDynArray.cpp
// GraphicsStructures::Object's clip key cursors (+0x18C; Object::Object 0x0054F990)
// FUNCTION: 0x0054C810 ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray
template ECBase::ECDynArray<Animation::TrackCursor>::ECDynArray(unsigned int count);

// From src/Core/0x0054CB50_ECBase_ECDynArray_Clear.cpp
// GraphicsStructures::ObjectNodeEmitter::shapes (+0x4C4; Object::UnbindEmittersFromPhysics 0x0054E0C0)
// FUNCTION: 0x0054CB50 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::Clear(bool release);

// From src/Core/0x004F3BA0_Core_VectorClear.cpp
namespace Core
{
template <class T> struct VecOwner : public std::vector<T>
{
    void VectorClear(bool freeStorage);
};

// FUNCTION: 0x004F3BA0
template <class T> void VecOwner<T>::VectorClear(bool freeStorage)
{
    if (freeStorage)
    {
        this->clear();
        std::vector<T>().swap(*this);
        return;
    }
    if (!this->empty())
    {
        this->resize(0);
    }
}

struct Elem8
{
    int a;
    int b;
};
template struct VecOwner<Elem8>;
} // namespace Core

// From src/Core/0x005728B0_ECBase_ECDynArray_At.cpp
// Not an ECDynArray member: the element block is read at +0, unchecked, as
// GraphicsStructures::Array keeps it (Object::FindTriggerVertexNearSegment
// 0x00543910 calls it on an Array<Math::Vector4f> whose size it reads at +4).
// FUNCTION: 0x005728B0
template <>
inline __declspec(noinline) Math::Vector4f &GraphicsStructures::Array<Math::Vector4f>::operator[](unsigned int index)
{
    return data[index];
}
extern __declspec(selectany) Math::Vector4f &(
    GraphicsStructures::Array<Math::Vector4f>::*const g_emit_ArrayVector4f_Index)(unsigned int) =
    &GraphicsStructures::Array<Math::Vector4f>::operator[];

// From
// src/Core/0x00573200_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
// FUNCTION: 0x00573200
template <> GraphicsStructures::Array<Math::Point4f>::Array(const Array &other) : data(0)
{
    operator=(other);
}

// From src/Core/0x00573250_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00573250
template <> GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> >::~Array()
{
    if (data)
    {
        delete[] data;
    }
}

// From src/Core/0x0062D2A0_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x0062D2A0
// The (ability, item) entries of AbilityChains::CollectEntriesNotIn, CreatureAbilities' queued abilities and
// CCCreatureStats::RefreshQueuedAbilities; the default entry is AbilityChains::s_outOfRangeEntry's {0, -1}.
template <> inline __declspec(noinline) ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        Elem8 value(0, 0xffffffff);
        resize(count, value);
    }
}

void dao_emit_ECDynArray_Elem8_ctor(ECBase::ECDynArray<Elem8> *p, unsigned int count)
{
    p->ECBase::ECDynArray<Elem8>::ECDynArray(count);
}
