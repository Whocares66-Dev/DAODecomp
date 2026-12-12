#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointer.h"
#include <string>
#include <vector>
#include <stddef.h>
namespace Graphics
{
class MaterialPixelShader;
class MaterialVertexShader;
} // namespace Graphics

namespace Graphics
{
class MaterialShaderManager : public Graphics::IMemoryFootprint
{
  public:
    virtual void PurgeReleased();                                                  // new slot 2, 0x004FDA20
    virtual ~MaterialShaderManager();                                              // override slot 0, 0x004FD790
    virtual void GetMemoryFootprint(int *, int *);                                 // override slot 1, 0x004FD470
    void AddPixelShader(Multithreading::SynchSafePointer<MaterialPixelShader> shader);   // 0x004FE1A0
    void AddVertexShader(Multithreading::SynchSafePointer<MaterialVertexShader> shader); // 0x004FE100
    static Graphics::MaterialShaderManager *Get();                                 // 0x004FE090
    // the name is an ECString (BinkVideo::CreateDrawResources 0x004D7540 builds it
    // with ECString(const wchar_t *) 0x004C2480 and passes its address)
    Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> GetPixelShader(
        const ECBase::ECString &name); // 0x004FE680
    Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> GetVertexShader(
        const ECBase::ECString &name); // 0x004FE7F0
    Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> LoadVertexShader(
        const ECBase::ECString &name,
        const Multithreading::SynchSafePointer<MaterialVertexShader> *existing); // 0x004FE3D0
    MaterialShaderManager();                                               // 0x004FE020
    void ReloadPixelShaders();                                             // 0x004FE580
    void ReloadVertexShaders();                                            // 0x004FE600
    Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> LoadPixelShader(
        const ECBase::ECString &name,
        const Multithreading::SynchSafePointer<MaterialPixelShader> *existing); // 0x004FE240

    static ECBase::ECString s_pixelShaderExtension;
    static ECBase::ECString s_vertexShaderExtension;

    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialVertexShader> > vertexShaders; // +0x4
    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialPixelShader> > pixelShaders;   // +0x14
};
} // namespace Graphics
