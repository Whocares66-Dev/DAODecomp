#pragma once
// GUI::GUISystem: generated from tools/classview.py (matched methods and proven members), base IGUISystem.
#include "IGUISystem.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <map>
#include <vector>
namespace GraphicsStructures { class SelectionBox; }
namespace GUI { class GUIScene; }
class ScaleformManager;
namespace GUI {
class GUISystem : public IGUISystem {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // slot 0
    virtual void* Clone();  // slot 1
    virtual int RegisterClass();  // slot 2
    virtual void RegisterMessageHandlers();  // slot 3
    virtual bool Initialize(void* arg);  // slot 5
    virtual void vf18();  // slot 6
    virtual void Shutdown();  // slot 7
    virtual void Update(float a, float b, int c);  // slot 8
    virtual void SetGuiVisible(bool visible);  // slot 11
    virtual int SceneIdByName(const ECBase::ECString& name);  // slot 12
    virtual void OpenScreen(unsigned int name);  // slot 17
    virtual void CloseScreen(unsigned int name);  // slot 18
    virtual void HideScreen(void* name);  // slot 19
    virtual void CacheScene(unsigned int id);  // slot 20
    virtual void UncacheScene(unsigned int id);  // slot 21
    virtual void DisplayStatusMessage(void* text, unsigned int colour);  // slot 23
    virtual int Scene(int key);  // slot 24
    virtual void SetCursor(ECBase::ECString* name);  // slot 68
    virtual void SetDefaultCursorName(const ECBase::ECString& name);  // slot 69
    virtual void MouseOverInterface();  // slot 71
    virtual int GetSelectionBox();  // slot 72
    virtual void PlayGUISound(int row, void* column);  // slot 73
    virtual void PlaySound(void* eventName);  // slot 74
    virtual void PlayOutroByName(void* name);  // slot 81
    virtual void vf148();  // slot 82
    virtual void vf14C();  // slot 83
    virtual void vf150();  // slot 84
    void AddScene(int id, GUIScene* scene);  // 0x005240D0
    GUISystem(const GUISystem& other);  // 0x00524710
    bool HandleMessage_Message(int message);  // 0x00523920
    bool HandleMessage_SetCursorMessage(int message);  // 0x00523940
    bool HasViewportChanged();  // 0x00523A80
    void RegisterHandler_Message();  // 0x00523CF0
    void RegisterHandler_SetCursorMessage();  // 0x00523D50
    void UncacheAllScenes();  // 0x005241A0
    ~GUISystem();  // 0x00524880
    GUISystem();  // 0x00524240
    std::map<int, GUIScene*> scenes;  // +0x58
    char pad_0064[0x8];
    std::vector<unsigned int> cachedSceneIds;  // +0x6C
    bool guiVisible;  // +0x7C
    char pad_007D[0x3];
    int field80;  // +0x80
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr84;  // +0x84
    char pad_0094[0x18];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldAC;  // +0xAC
    char pad_00BC[0x10];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrCC;  // +0xCC
    GraphicsStructures::SelectionBox* unkDC;  // +0xDC
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE0;  // +0xE0
    int rectLeft, rectTop, rectRight, rectBottom;  // +0xF0
    bool viewportFlag;  // +0x100
    char pad_0101[3];
    ECBase::ECString name104;  // +0x104
    ScaleformManager* scaleformManager;  // +0x120
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr124;  // +0x124
    char pad_0134[0x4];
};
}
