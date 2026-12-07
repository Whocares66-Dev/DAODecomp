#pragma once
// Drafted by tools/gen_headers.py for Graphics::MaterialShaderManager: verify
// and fix; every line is from what matched files prove. sizeof 0x24
// (structs.csv / matched files), 1 virtual slots own, 2 overrides.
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
class MaterialShader;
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
    void AddPixelShader(Multithreading::SynchSafePointer<MaterialShader> shader);  // 0x004FE1A0
    void AddVertexShader(Multithreading::SynchSafePointer<MaterialShader> shader); // 0x004FE100
    static Graphics::MaterialShaderManager *Get();                                 // 0x004FE090
    // the name is an ECString (BinkVideo::CreateDrawResources 0x004D7540 builds it
    // with ECString(const wchar_t *) 0x004C2480 and passes its address)
    Multithreading::SynchSafePointer<Graphics::MaterialShader> GetPixelShader(
        const ECBase::ECString &name); // 0x004FE680
    Multithreading::SynchSafePointer<Graphics::MaterialShader> GetVertexShader(
        const ECBase::ECString &name); // 0x004FE7F0
    Multithreading::SynchSafePointer<Graphics::MaterialShader> LoadVertexShader(
        const ECBase::ECString &name,
        const Multithreading::SynchSafePointer<MaterialShader> *existing); // 0x004FE3D0
    MaterialShaderManager();                                               // 0x004FE020
    void ReloadPixelShaders();                                             // 0x004FE580
    void ReloadVertexShaders();                                            // 0x004FE600
    Multithreading::SynchSafePointer<Graphics::MaterialShader> LoadPixelShader(
        const ECBase::ECString &name,
        const Multithreading::SynchSafePointer<MaterialShader> *existing); // 0x004FE240

    static ECBase::ECString s_pixelShaderExtension;
    static ECBase::ECString s_vertexShaderExtension;

    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialVertexShader> > vertexShaders; // +0x4
    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialPixelShader> > pixelShaders;   // +0x14
};
} // namespace Graphics
typedef char Graphics__MaterialShaderManager_off_vertexShaders
    [offsetof(Graphics::MaterialShaderManager, vertexShaders) == 0x4 ? 1 : -1];
typedef char Graphics__MaterialShaderManager_off_pixelShaders
    [offsetof(Graphics::MaterialShaderManager, pixelShaders) == 0x14 ? 1 : -1];
typedef char Graphics__MaterialShaderManager_size[sizeof(Graphics::MaterialShaderManager) == 0x24 ? 1 : -1];

// Free functions defined in MaterialShaderManager.cpp, declared here once for all users.
namespace Graphics
{
void SetForceSimplePixelShader(bool);
} // namespace Graphics
