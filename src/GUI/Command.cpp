// The original translation unit of the object 0x007B1650..0x007B1730 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIPaperdoll.h"
#include "Graphics/GraphicsDriver.h"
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
#include "GUI/ComposeMorphTask.h"
#include "ECResMan/ReadRequest.h"
#include "GraphicsStructures/Object.h"
#include "Multithreading/ThreadManager.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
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
#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatListRef.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include <stdio.h>

extern LodManager g_lodManager;

extern CClientExoApp *g_clientExoApp;

extern ECBase::ECString g_paperCreatureTag;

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

// Asks Math/VectorUA4f.h and GUI/HeadPreset.h for the constructors that leave a vector unwritten.
#pragma warning(disable : 4716)
#include "AnimBaseWield.h"

extern "C" void _ReadBarrier();

#pragma intrinsic(_ReadBarrier)

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_paperCreatureTag;

extern ECBase::ECDynArray<CCCreature *> g_paperdollCreatures;

extern Map<unsigned int, Multithreading::SynchSafePointer<GraphicsStructures::Morph> > g_paperdollHeadMorphByCreature;

extern const unsigned int DAT_00AF046C;

namespace CharGen
{
void __cdecl ReleaseRims();

}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

// Helper for RegisterHandler_* message handler construction.

// The token object of that name is cleared: the name is the caller's temporary.

// The morph material's part and parameter names are the caller's temporaries
// (the parameter is built first).

// ReadWStringById constructs its output in caller-provided storage.

// Explicit construction keeps the temporary's address independent of the
// constructor return value.

typedef ECBase::ECList<ECFileAccess::DirectoryEntry> DirectoryList;

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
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
        return &defaultValue;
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
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

namespace ECFileAccess
{
bool FindFiles(const ECBase::ECString &directory, const ECBase::ECString &pattern, DirectoryList &files, bool sort);

}

typedef GUI::GUIPaperdoll::CharData SeededCharacter;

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

// inline, not forced: the original stores the height to the stack and reloads it
// before the multiply, and the SubHomogeneous argument registers follow from that

// The configuration's tattoo names, read through the const vector: size() and
// the checked const operator[] (BuildTattooList 0x00804390).

// The field stores its list offset relative to the image data.
__forceinline Gff4::ListReader Gff4::StructReader::ReadList(void *valueRef)
{
    const Gff4::Field *field = static_cast<const Gff4::Field *>(valueRef);
    if (field)
    {
        int fieldOffset = field->offset;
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
        int fieldOffset = field->offset;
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

using ECBase::ECDynArray;

using ECBase::ECString;

using Gff4::FlatFile;

using Gff4::FlatRef;

namespace GUI
{
void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

}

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

static __forceinline Gff4::Field *FindField(FlatRef &ref, unsigned id)
{
    return ref.GetTemplateView().FindFieldById(id);
}

typedef Map<unsigned, int> AbilityMap;
