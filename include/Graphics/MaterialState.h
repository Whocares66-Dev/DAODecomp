#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialSamplerState.h"
#include "Graphics/DeviceStatePair.h"

namespace Graphics
{
class MaterialPixelShader;
class GraphicsDriver;

// A material's device-state block. RTTI: IMemoryFootprint at +0 (vftable
// 0x00AF4004), SynchSafePointerList<MaterialState> at +4 (its
// SynchSafePointerListBase virtual at +0x64, vftable 0x00AF3FF8). Built by
// 0x004FB6B0.
class MaterialState : public Multithreading::SynchSafePointerList<MaterialState>, public IMemoryFootprint
{
  public:
    MaterialState(GraphicsDriver *driver);                                                      // 0x004FB6B0
    virtual ~MaterialState();                                                                   // 0x004FB7E0
    virtual void GetMemoryFootprint(int *total, int *video);                                    // 0x004FA100
    DeviceStatePair *FindDeviceState(int state);                                                // 0x004FA270
    void CreateDeviceStates(Multithreading::SynchSafePointer<MaterialPixelShader> *material);   // 0x004FA490
    bool SetMaterialObject(Multithreading::SynchSafePointer<MaterialPixelShader> *pixelShader); // 0x004FA8C0
    ECBase::ECDynArray<DeviceStatePair> &GetDeviceStates();       // folded with ConsoleString::GetColor (0x00844A80)
    ECBase::ECDynArray<MaterialSamplerState> &GetSamplerStates(); // 0x00423DF0
    unsigned int GetSerial();                                     // folded Stub::GetDword_0x4C (0x00424060)
    bool IsValid();
    void AddDeviceStatePair(const DeviceStatePair *pair); // 0x004FA480
    ECBase::ECString *GetName();                          // 0x004F9390
    // Parsers of the XML state names and values: ecx is this, though the bodies
    // never read it (ret 4).
    int ParseDeviceStateName(const ECBase::ECString &name);                           // 0x004F93B0
    unsigned int ParseDeviceStateValue(const ECBase::ECString &value);                // 0x004F98B0
    int ParseSamplerStateName(const ECBase::ECString &name);                          // 0x004F9DE0
    unsigned int ParseSamplerStateValue(const ECBase::ECString &value);               // 0x004F9F10
    void AddDeviceState(const ECBase::ECString &name, const ECBase::ECString &value); // 0x004FA430
    void AddSamplerState(int stage, const ECBase::ECString &name, const ECBase::ECString &value,
                         const ECBase::ECString &texture);             // 0x004FB8B0
    void SetName(const ECBase::ECString &name);                        // 0x0050C500
    void Clone(Multithreading::SynchSafePointer<MaterialState> *into); // 0x004FBA20
    void Finalize();                                                   // 0x005BDCF0 (folded no-op)
    ECBase::ECString name;                                             // +0x08 (0x004FB734)
    bool valid;                                                        // +0x24 (0x004FB78E)
    ECBase::ECDynArray<DeviceStatePair> deviceStates;                  // +0x28 (0x004FB743)
    ECBase::ECDynArray<MaterialSamplerState> samplerStates;            // +0x38 (0x004FB752)
    GraphicsDriver *driver;                                            // +0x48 (0x004FB78B)
    unsigned int serial;                                               // +0x4C (0x004FB797)
    unsigned short samplerMask;                                        // +0x50 (0x004FB7A9)
    // +0x54: a target of the +0x30 SynchSafePointer family (SetMaterialObject
    // 0x004FA8C0 makes it weak with 0x004FD430); which shader class it holds is
    // not settled
    Multithreading::SynchSafePointer<MaterialPixelShader> shader;
    Multithreading::SynchSafePointer<MaterialState> self; // +0x5C: assigned this (0x004FB7A4)
    static unsigned int s_nextId;
};
} // namespace Graphics
