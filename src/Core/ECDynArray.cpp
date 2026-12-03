#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Achievement.h"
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
#include "GraphicsStructures/ExportValue.h"
#include "Multithreading/Thread.h"
#include "Renderer/FrameBufferFilter.h"
#include <utility>

class AchievementRecord;
class AbilityInstance;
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
typedef std::pair<unsigned int, float> LodBand;
typedef std::pair<unsigned int, unsigned int> IdPair;
typedef VfxManager::KeptEffect VisualEffectEntry;
typedef std::pair<ECString, ECString> StringPair;
typedef GraphicsStructures::EmitterAttachmentShape AttachmentShape;
typedef GraphicsStructures::ExportValue ExportValue;

// The executable calls these VC8 vector members out of line.
template <> std::vector<ECString>::~vector();
template <> std::vector<Graphics::MaterialTextureDeclaration>::~vector();
template <>
std::vector<Graphics::MaterialTextureDeclaration> &std::vector<Graphics::MaterialTextureDeclaration>::operator=(
    const std::vector<Graphics::MaterialTextureDeclaration> &other);
template <>
std::vector<Attribute<TlkString> > &std::vector<Attribute<TlkString> >::operator=(
    const std::vector<Attribute<TlkString> > &other);
template <> std::vector<PrereqItem> &std::vector<PrereqItem>::operator=(const std::vector<PrereqItem> &other);
template <> std::pair<unsigned int, float>::pair();
template <> void std::vector<Resources>::resize(size_type, Resources);
template <> unsigned int &ECBase::ECDynArray<unsigned int>::operator[](unsigned int);
unsigned int DAT_00c33ae4;
template <> void std::vector<unsigned int>::push_back(const unsigned int &value);
template <> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);
template <> bool std::operator==(const std::vector<Attribute<ECString> > &, const std::vector<Attribute<ECString> > &);
template <> bool std::operator==(const std::vector<Attribute<int> > &, const std::vector<Attribute<int> > &);
template <> bool std::operator==(const std::vector<Attribute<bool> > &, const std::vector<Attribute<bool> > &);
template <> bool std::operator==(const std::vector<Attribute<short> > &, const std::vector<Attribute<short> > &);
template <> bool std::operator==(const std::vector<Attribute<float> > &, const std::vector<Attribute<float> > &);
template <>
bool std::operator==(const std::vector<Attribute<TlkString> > &, const std::vector<Attribute<TlkString> > &);

template <class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

template <class T> unsigned int ECBase::ECDynArray<T>::GetSize()
{
    return this->size();
}

template <class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

template <class T> int ECBase::ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return it - this->begin();
}

template <class T> void ECBase::ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}

template <class T> bool ECBase::ECDynArray<T>::IsEmpty()
{
    return this->InlineSize() == 0;
}

template <class T> void ECBase::ECDynArray<T>::ReserveIfAboveSize(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void ECBase::ECDynArray<T>::Reserve(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void *ECBase::ECDynArray<T>::GetAt(unsigned int index)
{
    if (index < this->size())
    {
        return &this->CheckedAt(index);
    }
    return &s_default;
}

template <class T> void ECBase::ECDynArray<T>::Resize(unsigned int count)
{
    this->resize(count);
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
template <> void *ECBase::ECDynArray<Offer>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}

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
template <> void *ECBase::ECDynArray<AddInItem>::At(unsigned int index)
{
    AddInItem *result;
    if (index < InlineSize())
    {
        result = &CheckedAt(index);
    }
    else
    {
        result = &s_default;
    }
    return result;
}

// FUNCTION: 0x004BC4E0 ECBase::ECDynArray<Multithreading::TaskQueue*>::Back
template TaskQueue *&ECBase::ECDynArray<TaskQueue *>::Back();

// FUNCTION: 0x004C5B30 ECBase::ECDynArray<ECString >::Contains
template bool ECBase::ECDynArray<ECString>::Contains(const ECString &);

// FUNCTION: 0x004E7850 ECBase::ECDynArray<void* >::At
template void *ECBase::ECDynArray<void *>::At(unsigned int);

// FUNCTION: 0x004F3720
template <> ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECDynArray &source)
{
    Assign(source);
}

// FUNCTION: 0x004F3CE0
template <>
ECBase::ECDynArray<Math::VectorUA4f> &ECBase::ECDynArray<Math::VectorUA4f>::operator=(const ECDynArray &other)
{
    Assign(other);
    return *this;
}

// FUNCTION: 0x004FA180 ECBase::ECDynArray<Multithreading::SynchSafePointer<void>* >::Back
template Multithreading::SynchSafePointer<void> *&ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *>::Back();

// FUNCTION: 0x004FD940
template <> void ECBase::ECDynArray<ShaderPointer>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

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
template <> void ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll(bool freeStorage)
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

// FUNCTION: 0x00535280 ECBase::ECDynArray<Math::Float4>::`default constructor closure'
void InstantiateFloat4ArrayConstructor()
{
    ECBase::ECDynArray<Math::Float4> arrays[5];
}

// FUNCTION: 0x00535290 ECBase::ECDynArray<float>::`default constructor closure'
void InstantiateFloatArrayConstructor()
{
    ECBase::ECDynArray<float> arrays[5];
}

// FUNCTION: 0x00541A10
template <> ECDynArray<AttachmentShape>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        resize(count);
    }
}

// FUNCTION: 0x00541AA0 ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape >::ResizeZeroFilled
template void ECBase::ECDynArray<GraphicsStructures::EmitterAttachmentShape>::ResizeZeroFilled(unsigned int);

// FUNCTION: 0x00544C60 ECBase::ECDynArray<ExportValue>::At
template void *ECDynArray<ExportValue>::At(unsigned int);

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

// FUNCTION: 0x00549A00 ECBase::ECDynArray<ExportValue>::Back
template ExportValue &ECDynArray<ExportValue>::Back();

// FUNCTION: 0x0054C960 ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C9E0 ECBase::ECDynArray<Animation::BlendNode >::ECDynArray
template ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int);

// FUNCTION: 0x0054CAB0 ECBase::ECDynArray<Animation::ClipContribution >::ECDynArray
template ECBase::ECDynArray<Animation::ClipContribution>::ECDynArray(unsigned int);

// FUNCTION: 0x005567E0
template <> void ECBase::ECDynArray<float>::Clear(bool release)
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

// FUNCTION: 0x00567D10 ECBase::ECDynArray<GraphicsStructures::ModelExport >::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::ModelExport>::ECDynArray(unsigned int);

// FUNCTION: 0x005683F0
template <> void ECBase::ECDynArray<BlueprintPointer>::Clear()
{
    this->erase(this->begin(), this->end());
}

// FUNCTION: 0x00568430 std::vector<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::operator=
template std::vector<BlueprintPointer> &std::vector<BlueprintPointer>::operator=(const std::vector<BlueprintPointer> &);

// FUNCTION: 0x00568570 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Assign
template <> ECBase::ECDynArray<BlueprintPointer> &ECBase::ECDynArray<BlueprintPointer>::Assign(const ECDynArray &other)
{
    std::vector<BlueprintPointer>::operator=(other);
    return *this;
}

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

// FUNCTION: 0x005D6390 ECBase::ECDynArray<std::pair<ECBase::ECString,ECBase::ECString> >::At
template void *ECBase::ECDynArray<StringPair>::At(unsigned int);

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
template <> void *ECBase::ECDynArray<Attribute<int> >::At(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}

// FUNCTION: 0x005E0890 ECBase::ECDynArray<Attribute<int> >::operator==
template bool ECBase::ECDynArray<Attribute<int> >::operator==(const ECBase::ECDynArray<Attribute<int> > &);

// FUNCTION: 0x005E0F00 ECBase::ECDynArray<Attribute<ECString> >::operator=
template ECBase::ECDynArray<Attribute<ECString> > &ECBase::ECDynArray<Attribute<ECString> >::operator=(
    const ECBase::ECDynArray<Attribute<ECString> > &);

// FUNCTION: 0x005E1070
template <> void ECBase::ECDynArray<Attribute<ECString> >::Resize(unsigned int count)
{
    resize(count, Attribute<ECString>());
}

// FUNCTION: 0x005E1310 ECBase::ECDynArray<Attribute<ECString> >::ECDynArray
template ECBase::ECDynArray<Attribute<ECString> >::ECDynArray(const ECBase::ECDynArray<Attribute<ECString> > &);

// FUNCTION: 0x005E34E0 ECBase::ECDynArray<Attribute<int> >::ECDynArray
template ECBase::ECDynArray<Attribute<int> >::ECDynArray(const ECBase::ECDynArray<Attribute<int> > &);

// FUNCTION: 0x005E3540 ECBase::ECDynArray<Attribute<int> >::operator=
template ECBase::ECDynArray<Attribute<int> > &ECBase::ECDynArray<Attribute<int> >::operator=(
    const ECBase::ECDynArray<Attribute<int> > &);

// FUNCTION: 0x005E3560
template <> ECBase::ECDynArray<Attribute<ECString> >::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        Resize(count);
    }
}

// FUNCTION: 0x005E35D0
template <> void ECBase::ECDynArray<Attribute<ECString> >::Clear(bool release)
{
    if (release)
    {
        clear();
        std::vector<Attribute<ECString> >().swap(*this);
    }
    else if (!empty())
    {
        Resize(0);
    }
}

// FUNCTION: 0x005E36C0 ECBase::ECDynArray<std::pair<int,int>>::ECDynArray
template ECBase::ECDynArray<Resolution>::ECDynArray(unsigned int);

// FUNCTION: 0x005E3D00 ECBase::ECDynArray<Attribute<int> >::ECDynArray
template ECBase::ECDynArray<Attribute<int> >::ECDynArray(unsigned int);

// FUNCTION: 0x005E3D80 ECBase::ECDynArray<Attribute<int> >::Clear
template void ECBase::ECDynArray<Attribute<int> >::Clear(bool);

// FUNCTION: 0x005E6B00
template <> ECBase::ECDynArray<ECBase::ECDynArray<ECString> >::ECDynArray(const ECDynArray &source)
{
    std::vector<ECBase::ECDynArray<ECString> >::operator=(source);
}

// FUNCTION: 0x005FE590
template <> void *ECBase::ECDynArray<CSAreaList::Entry>::At(unsigned int index)
{
    if (index < size())
    {
        return &ElementAt(index);
    }
    return &s_default;
}

// FUNCTION: 0x005FE5E0 ECBase::ECDynArray<TagIndexEntry >::At
template void *ECBase::ECDynArray<TagIndexEntry>::At(unsigned int);

// FUNCTION: 0x005FFEF0 ECBase::ECDynArray<TagIndexEntry >::RemoveAt
template void ECBase::ECDynArray<TagIndexEntry>::RemoveAt(unsigned int);

// FUNCTION: 0x00601B10 ECBase::ECDynArray<TagIndexEntry >::InsertAt
template void ECBase::ECDynArray<TagIndexEntry>::InsertAt(TagIndexEntry const &, unsigned int);

// FUNCTION: 0x0060F0D0 ECBase::ECDynArray<int >::Back
template int &ECBase::ECDynArray<int>::Back();

// The out-of-line accessor used by ChunkPool<160> has its own default record.
// FUNCTION: 0x00616C40 ECBase::ECDynArray<unsigned int>::operator[]
template <> __declspec(noinline) unsigned int &ECBase::ECDynArray<unsigned int>::operator[](unsigned int index)
{
    if (index < InlineSize())
        return CheckedAt(index);
    return DAT_00c33ae4;
}

extern __declspec(selectany) unsigned int &(ECDynArray<unsigned int>::*const g_chunkRecordAccessor)(unsigned int) =
    &ECDynArray<unsigned int>::operator[];

// FUNCTION: 0x00616D90 ECBase::ECDynArray<ECString >::RemoveAt
template void ECBase::ECDynArray<ECString>::RemoveAt(unsigned int);

// FUNCTION: 0x00618800 ECBase::ECDynArray<std::pair<unsigned int,float> >::Clear
template void ECBase::ECDynArray<LodBand>::Clear(bool);

// FUNCTION: 0x00621EF0 ECBase::ECDynArray<AchievementRecord* >::At
template void *ECBase::ECDynArray<AchievementRecord *>::At(unsigned int);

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
template <> bool ECBase::ECDynArray<IdPair>::Contains(const IdPair &value)
{
    return std::find_if(begin(), end(), IdPairMatches(value)) != end();
}

// FUNCTION: 0x0062B140
template <> int ECBase::ECDynArray<IdPair>::IndexOf(const IdPair &value)
{
    std::vector<IdPair>::iterator it = std::find_if(begin(), end(), IdPairMatches(value));
    if (it == end())
    {
        return -1;
    }
    return it - begin();
}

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
template <> void ECDynArray<SoundEventInstance *>::Clear(bool freeMemory)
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

// FUNCTION: 0x00635100 ECBase::ECDynArray<Attribute<bool> >::ECDynArray
template ECBase::ECDynArray<Attribute<bool> >::ECDynArray(unsigned int);

// FUNCTION: 0x00635180 ECBase::ECDynArray<Attribute<bool> >::Resize
template void ECBase::ECDynArray<Attribute<bool> >::Resize(unsigned int);

// CCParty and the exploration camera share this pointer-deleting loop at 0x006352C0.
template <class T> void ECDynArray<T>::DeleteAll(bool release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        T member = ElementAt(i);
        delete member;
    }
    if (release)
    {
        clear();
        std::vector<T>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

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

// FUNCTION: 0x0068F840
template <> void ECBase::ECDynArray<GUI::GUIScreenshotInfo *>::DestroyAll(char freeStorage)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        GUI::GUIScreenshotInfo *screenshot = std::vector<GUI::GUIScreenshotInfo *>::operator[](i);
        if (screenshot != 0)
        {
            delete screenshot;
        }
    }
    if (freeStorage)
    {
        erase(begin(), end());
        std::vector<GUI::GUIScreenshotInfo *>().swap(*this);
        return;
    }
    resize(0);
}

// FUNCTION: 0x006968B0 ECBase::ECDynArray<CCVisualEffect* >::At
template void *ECBase::ECDynArray<CCVisualEffect *>::At(unsigned int);

// FUNCTION: 0x00699560
template <> void ECDynArray<AnimationEvent *>::DeleteAll(bool release)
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

// FUNCTION: 0x0069BD60 ECBase::ECDynArray<ECString >::GetOrDefault
template ECString *ECBase::ECDynArray<ECString>::GetOrDefault(unsigned int);

// FUNCTION: 0x006A4830 ECBase::ECDynArray<CGameEffect* >::At
template void *ECBase::ECDynArray<CGameEffect *>::At(unsigned int);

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

// FUNCTION: 0x006CE860 ECBase::ECDynArray<void* >::InsertAt
template void ECBase::ECDynArray<void *>::InsertAt(void *const &, unsigned int);

// FUNCTION: 0x006EF030
template <> ConversationRecord **ECBase::ECDynArray<ConversationRecord *>::GetLast()
{
    return &(size() ? back() : s_default);
}

// FUNCTION: 0x006F0FE0 ECBase::ECDynArray<Attribute<TlkString> >::operator==
template bool ECBase::ECDynArray<Attribute<TlkString> >::operator==(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F1000 ECBase::ECDynArray<Attribute<TlkString> >::operator!=
template bool ECBase::ECDynArray<Attribute<TlkString> >::operator!=(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F11F0 ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray
template ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F1250 ECBase::ECDynArray<Attribute<TlkString> >::operator=
template ECBase::ECDynArray<Attribute<TlkString> > &ECBase::ECDynArray<Attribute<TlkString> >::operator=(
    const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F12C0
template <> void ECBase::ECDynArray<Attribute<TlkString> >::Resize(unsigned int count)
{
    resize(count, LocString());
}

// FUNCTION: 0x006F1660
template <> ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        Resize(count);
    }
}

// FUNCTION: 0x006FC420 ECBase::ECDynArray<ArmyInfo* >::operator[]
template __declspec(noinline) ArmyInfo *&ECBase::ECDynArray<ArmyInfo *>::operator[](unsigned int);

// FUNCTION: 0x00703410 ECBase::ECDynArray<ScriptVariable >::Back
template ScriptVariable &ECBase::ECDynArray<ScriptVariable>::Back();

// FUNCTION: 0x0071D580
template <> void ECBase::ECDynArray<void *>::SwapRemoveAt(unsigned int index)
{
    if (RawFirst() && index < size())
    {
        void *&last = *(end() - 1);
        *(begin() + index) = last;
        resize(InlineSize() - 1, 0);
    }
}

// FUNCTION: 0x00721940 ECBase::ECDynArray<Attribute<bool> >::Clear
template void ECBase::ECDynArray<Attribute<bool> >::Clear(bool);

// FUNCTION: 0x0072BC30 ECBase::ECDynArray<PrereqItem >::operator=
template ECBase::ECDynArray<PrereqItem> &ECBase::ECDynArray<PrereqItem>::operator=(
    const ECBase::ECDynArray<PrereqItem> &);

// FUNCTION: 0x0072C7E0 ECBase::ECDynArray<unsigned int>::ReserveIfAboveSize
template void ECBase::ECDynArray<unsigned int>::ReserveIfAboveSize(unsigned int);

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
template <> int ECBase::ECDynArray<unsigned int>::FindOrAppend(const unsigned int &value)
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

// FUNCTION: 0x0076B590 ECBase::ECDynArray<Attribute<unsigned int> >::ECDynArray
template ECBase::ECDynArray<Attribute<unsigned int> >::ECDynArray(unsigned int);

// FUNCTION: 0x0076B610 ECBase::ECDynArray<Attribute<unsigned int> >::Clear
template void ECBase::ECDynArray<Attribute<unsigned int> >::Clear(bool);

// FUNCTION: 0x00770FA0
template <> ECDynArray<void *>::~ECDynArray()
{
    DeleteAll(false);
}

// FUNCTION: 0x00796940
template <> void ECBase::ECDynArray<CreatureProperty *>::DeleteAllVirtual(unsigned char freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
        delete this->ElementAt(i);
    if (freeStorage)
    {
        this->clear();
        std::vector<CreatureProperty *>().swap(*this);
    }
    else
        this->resize(0, 0);
}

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
template <> void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

template <>
void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

template <>
void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::VectorEraseAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

template <>
void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::VectorEraseAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

// FUNCTION: 0x00807AE0
template <> void ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::FUN_00807AE0(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

// FUNCTION: 0x007B2780 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight >::At
template void *ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At(unsigned int);

// FUNCTION: 0x007B27F0
template <> void *ECBase::ECDynArray<Attribute<float> >::At(unsigned int index)
{
    if (index < size())
    {
        return &ElementAt(index);
    }
    return &s_default;
}

// FUNCTION: 0x007B2830 ECBase::ECDynArray<GUI::GUIPaperdoll::CharData* >::At
template void *ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>::At(unsigned int);

// FUNCTION: 0x007B6950 ECBase::ECDynArray<Attribute<float> >::operator==
template bool ECBase::ECDynArray<Attribute<float> >::operator==(const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B6970 ECBase::ECDynArray<Attribute<float> >::operator!=
template bool ECBase::ECDynArray<Attribute<float> >::operator!=(const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B6F20 ECBase::ECDynArray<Attribute<float> >::operator=
template ECBase::ECDynArray<Attribute<float> > &ECBase::ECDynArray<Attribute<float> >::operator=(
    const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B7440
template <> void ECDynArray<Multithreading::Thread *>::DeleteAllVirtual(unsigned char release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        Multithreading::Thread *thread = ElementAt(i);
        if (thread != 0)
        {
            delete thread;
        }
    }
    if (release)
    {
        clear();
        std::vector<Multithreading::Thread *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

// FUNCTION: 0x007CEE30 ECBase::ECDynArray<EC::Cutscene::Actor::Action* >::At
template void *ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::At(unsigned int);

// FUNCTION: 0x007D55F0 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord >::RemoveAt
template void ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::RemoveAt(unsigned int);

// FUNCTION: 0x007D7AC0
template <> void ECBase::ECDynArray<Resources>::SwapRemoveAt(unsigned int index)
{
    if (this->RawFirst() == 0)
    {
        return;
    }
    if (index < this->size())
    {
        Resources &last = *(this->end() - 1);
        *(this->begin() + index) = last;
        this->resize(this->InlineSize() - 1);
    }
}

// FUNCTION: 0x007F6950 ECBase::ECDynArray<MapLocationConnection >::operator[]
template __declspec(noinline) MapLocationConnection &ECBase::ECDynArray<MapLocationConnection>::operator[](
    unsigned int);

// FUNCTION: 0x0080D430 ECBase::ECDynArray<MapTrailPoint >::At
template void *ECBase::ECDynArray<MapTrailPoint>::At(unsigned int);

// FrameBufferStage deletes its filters through this folded pointer-array
// implementation.
// FUNCTION: 0x0081EEB0
template <> void ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll(bool release)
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

// FUNCTION: 0x00A2DAB0 ECBase::ECDynArray<ECString* >::At
template void *ECBase::ECDynArray<ECString *>::At(unsigned int);

// FUNCTION: 0x00A2E710
template <> void ECBase::ECDynArray<ECString *>::DeleteAll(bool release)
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

// FUNCTION: 0x00A2F130
template <> void ECBase::ECDynArray<Resources>::Clear()
{
    Clear(false);
}

// FUNCTION: 0x00A47520 ECBase::ECDynArray<Vector3 >::At
template void *ECBase::ECDynArray<Vector3>::At(unsigned int);

// FUNCTION: 0x00A478E0 ECBase::ECDynArray<Vector3 >::RemoveAt
template void ECBase::ECDynArray<Vector3>::RemoveAt(unsigned int);

// FUNCTION: 0x00A480A0 ECBase::ECDynArray<Vector3 >::InsertAt
template void ECBase::ECDynArray<Vector3>::InsertAt(Vector3 const &, unsigned int);

// FUNCTION: 0x00A59860
template <> void ECBase::ECDynArray<RIMTree *>::DeleteAll(bool release)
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

template <class Iterator> static __forceinline Iterator AdvanceIterator(Iterator it, unsigned int offset)
{
    it += offset;
    return it;
}

template <class T> void ECBase::ECDynArray<T>::RemoveRange(unsigned int index, unsigned int count)
{
    if (RawFirst() && index < size())
    {
        if (index + count >= size())
            erase(AdvanceIterator(begin(), index), end());
        else
            erase(AdvanceIterator(begin(), index), AdvanceIterator(AdvanceIterator(begin(), index), count));
    }
}

// FUNCTION: 0x00617B30 ECBase::ECDynArray<std::pair<unsigned int,float>>::RemoveRange
template void ECBase::ECDynArray<std::pair<unsigned int, float> >::RemoveRange(unsigned int, unsigned int);

// FUNCTION: 0x00A479A0 ECBase::ECDynArray<Vector3>::RemoveRange
template void ECBase::ECDynArray<Vector3>::RemoveRange(unsigned int, unsigned int);

// FUNCTION: 0x005419A0 ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::ECDynArray(unsigned int);

// FUNCTION: 0x0054C8A0
template <> ECBase::ECDynArray<GraphicsStructures::ExportValue>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count, GraphicsStructures::ExportValue());
}

// The executable's folded Clear for 4-byte elements (one body shared by the
// ECDynArray<int>, <unsigned int> and <void *> callers).
template <> void ECBase::ECDynArray<void *>::FUN_005198D0(bool releaseMemory)
{
    if (releaseMemory)
    {
        clear();
        std::vector<void *>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}

template <> void ECBase::ECDynArray<int>::FUN_005198D0(bool releaseMemory)
{
    if (releaseMemory)
    {
        clear();
        std::vector<int>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}

template <> void ECBase::ECDynArray<unsigned int>::FUN_005198D0(bool releaseMemory)
{
    if (releaseMemory)
    {
        clear();
        std::vector<unsigned int>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}
// FUNCTION: 0x005198D0
template <> void ECBase::ECDynArray<SoundEventInstance *>::FUN_005198D0(bool releaseMemory)
{
    if (releaseMemory)
    {
        clear();
        std::vector<SoundEventInstance *>().swap(*this);
    }
    else if (!empty())
    {
        resize(0);
    }
}

// FUNCTION: 0x0054B380
template <> int ECBase::ECDynArray<ECString>::FindOrAppend(const ECString &value)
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
