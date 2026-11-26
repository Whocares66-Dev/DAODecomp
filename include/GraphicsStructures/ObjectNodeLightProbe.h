#pragma once
// GraphicsStructures::ObjectNodeLightProbe, 0x1A0 bytes (structs.csv): no members of its own after ObjectNodeLight.
#include "GraphicsStructures/ObjectNodeLight.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
namespace GraphicsStructures {
class ObjectNodeLightProbe : public ObjectNodeLight {
public:
    ObjectNodeLightProbe(Object* owner, ObjectNodeBlueprint* blueprint);   // 0x0053CEC0
    virtual ~ObjectNodeLightProbe();                                         // 0x0053CF40
    virtual void* GetExportValue(int tag, unsigned char* outOwnerValue);     // 0x0053C920
    virtual void Score(const Math::Vector4f* center, float size, int room, int otherRoom);  // 0x0053D3E0
    virtual void GetMemoryFootprint(int* nodeBytes, int* otherBytes);        // 0x0053C9A0
    virtual void vf10();
    void* GetEnvMapHandle();                                                 // 0x0053C8E0
    float* GetIrradianceRed();                                               // 0x0053C8F0
    float* GetIrradianceGreen();                                             // 0x0053C900
    float* GetIrradianceBlue();                                              // 0x0053C910
};
typedef char ObjectNodeLightProbe_size_check[sizeof(ObjectNodeLightProbe) == 0x1A0 ? 1 : -1];

// The light probe's blueprint, 0x220 bytes (structs.csv): its environment map and three irradiance matrices.
class ObjectNodeLightProbeBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeLightProbeBlueprint();                                          // 0x0055FE50
    virtual ~ObjectNodeLightProbeBlueprint();                                 // 0x0055FA10
    virtual void GetMemoryFootprint(int* outBytes, int* outSecondBytes);      // 0x0055F790
    virtual ObjectNode* Instantiate(char** cursor, void* context, Object* owner, Object* crustTarget,
                                    ObjectBlueprint* objectBlueprint, int* readerWord);  // 0x0055F910
    virtual unsigned GetNodeSize();                                           // 0x0055FA90
    virtual void CollectResourceFootprint(void* collector);                   // 0x0055F710
    static void* __cdecl ConstructNode(void* memory, void* owner, void* blueprint);  // 0x0055F2E0
    void ClearIrradiance();                                                   // 0x0055F460
    bool LoadIrradianceFile(void* fileName);                                  // 0x0055FCB0
    void LoadEnvMap(std::wstring* name);                                      // 0x0055FED0
    ECBase::ECString envMapName;       // +0x130
    char envMapHandle[8];              // +0x14C (a SynchSafePointer)
    int unk154[3];                     // +0x154
    Math::Matrix4x4f irradianceRed;    // +0x160
    Math::Matrix4x4f irradianceGreen;  // +0x1A0
    Math::Matrix4x4f irradianceBlue;   // +0x1E0
};
typedef char ObjectNodeLightProbeBlueprint_size_check[sizeof(ObjectNodeLightProbeBlueprint) == 0x220 ? 1 : -1];
}
