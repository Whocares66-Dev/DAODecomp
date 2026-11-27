#include <vector>
#include "Graphics/MaterialShaderManager.h"
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointer.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialPixelShader.h"
#include "Resources.h"
#include "Multithreading/SynchSafePointerListBase.h"

namespace Graphics {
class MaterialShader;
}


namespace Multithreading {
template<>
SynchSafePointer<Graphics::MaterialShader>& SynchSafePointer<Graphics::MaterialShader>::operator=(const SynchSafePointer<Graphics::MaterialShader>& other)
{
    if (target != other.target) {
        if (target != 0) {
            int* vbt = *(int**)((char*)target + 0x30);
            SynchSafePointerListBase* list = (SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
            list->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        *(int*)&weak = *(const int*)&other.weak;
        if (target != 0) {
            int* vbt = *(int**)((char*)target + 0x30);
            SynchSafePointerListBase* list = (SynchSafePointerListBase*)((char*)target + 0x30 + vbt[1]);
            list->AddHolder(this, (bool)(unsigned char)weak);
        }
    }
    return *this;
}
}


namespace Graphics {
bool __cdecl IsValidResourceName(const ECBase::ECString& name);
}


extern unsigned int DAT_00AF046C;

void Graphics::MaterialShaderManager::AddPixelShader(Multithreading::SynchSafePointer<MaterialShader> shader)
{
    pixelShaders.push_back(shader);
    unsigned idx = pixelShaders.InlineSize() - 1;
    pixelShaders[idx].MakeWeak();
}

// FUNCTION: 0x004FD650
Graphics::MaterialShaderManager::~MaterialShaderManager()
{
}

// FUNCTION: 0x004FE020
Graphics::MaterialShaderManager::MaterialShaderManager()
    : vertexShaders(0), pixelShaders(0)
{
}

// FUNCTION: 0x004FE090
Graphics::MaterialShaderManager* Graphics::MaterialShaderManager::Get()
{
    static Graphics::MaterialShaderManager s_instance;
    return &s_instance;
}

// FUNCTION: 0x004FE240
Multithreading::SynchSafePointer<Graphics::MaterialShader> Graphics::MaterialShaderManager::LoadPixelShader(
    const ECBase::ECString* name,
    const Multithreading::SynchSafePointer<MaterialShader>* existing)
{
    ECBase::ECString fileName(*name);
    fileName.append(s_pixelShaderExtension);
    Multithreading::SynchSafePointer<MaterialShader> result(0);
    if (fileName.size() > 0x20 || !Graphics::IsValidResourceName(fileName)) {
        fileName.Assign(L"DefaultPixelShader.psh.fxo");
    }
    Resources res = Resources::Find(&fileName, DAT_00AF046C);
    if (res.resource != 0) {
        if (existing != 0) {
            result = *existing;
        } else {
            result = new MaterialPixelShader(name);
            AddPixelShader(result);
        }
        static_cast<MaterialPixelShader*>(result.Get())->Create(res);
    }
    result.MakeStrong();
    return result;
}
