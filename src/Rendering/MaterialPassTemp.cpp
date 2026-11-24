#include "Graphics/MaterialPassTemp.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialEffectPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialParam.h"

int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);

// the exe calls these vector members out of line (one folded body each: 0x0049D170 for 4-byte elements, 0x0040AB40
// for strings)
namespace std {
template<> void vector<unsigned int>::push_back(const unsigned int& value);
template<> void vector<Graphics::MaterialParam*>::push_back(Graphics::MaterialParam* const& value);
template<> void vector<ECBase::ECString>::push_back(const ECBase::ECString& value);
}
namespace ECBase {
// 0x0050BA70 (one folded body for 4-byte elements): the last element moves into the removed one's place
template<> void ECDynArray<void*>::RemoveAt(unsigned int index);
}

// FUNCTION: 0x00509090
void Graphics::MaterialPassTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(ECBase::ECString(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"PixelShader") == 0) {
            SetPixelShader(ECBase::ECString(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"VertexShader") == 0) {
            SetVertexShader(ECBase::ECString(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"State") == 0) {
            SetState(ECBase::ECString(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"Effect") == 0) {
            effect = ECBase::ECString(attributes[i + 1]);
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x005093A0
void Graphics::MaterialPassTemp::SetPixelShader(const ECBase::ECString& value)
{
    pixelShader = value;
}

// FUNCTION: 0x00509610
void Graphics::MaterialPassTemp::SetVertexShader(const ECBase::ECString& value)
{
    vertexShader = value;
}

// FUNCTION: 0x0050AF10
void Graphics::MaterialPassTemp::BuildPass()
{
    this->pass = new MaterialPass();
    this->pass->SetName(&name);
    // MaterialPass still declares its strings as std::wstring (the exe's are ECStrings, same layout)
    this->pass->SetVertexShaderName(reinterpret_cast<const std::wstring&>(vertexShader));
    this->pass->SetPixelShaderName(reinterpret_cast<const std::wstring&>(pixelShader));
    this->pass->LoadStateBlock(reinterpret_cast<const std::wstring&>(state));
    this->pass->SetRequiredStreams(&requiredStreams);

    unsigned count = params.Count();
    for (unsigned i = 0; i < count; ++i) {
        this->pass->AddParameter(params[i]);
    }

    count = internalParams.Count();
    for (unsigned i = 0; i < count; ++i) {
        if (internalParams[i]->usage != 0) this->pass->AddBinding(internalParams[i]);
    }

    this->pass->Validate();
}

// FUNCTION: 0x0050B0C0
void Graphics::MaterialPassTemp::BuildEffectPass()
{
    MaterialEffectPass* effectPass = new MaterialEffectPass();
    effectPass->SetName(name);
    effectPass->LoadFrameBufferEffect(effect);
    unsigned n = effectStages.size();
    if (n != 0) {
        for (unsigned i = 0; i < n; ++i)
            effectPass->AddStage(effectStages[i]);
    } else {
        effectPass->AddAllStages();
    }
    effectPass->Load();
    pass = effectPass;
}

// FUNCTION: 0x0050B2C0
void Graphics::MaterialPassTemp::Build()
{
    if (effect.empty()) {
        BuildPass();
        return;
    }
    BuildEffectPass();
}

// FUNCTION: 0x0050BD10
void Graphics::MaterialPassTemp::AddRequiredStream(const ECBase::ECString& streamName)
{
    requiredStreams.push_back(streamName);
}

// FUNCTION: 0x0050BD20
void Graphics::MaterialPassTemp::AddParam(Graphics::MaterialArtParameter* parameter, bool fromSet)
{
    if (parameter != 0) {
        if (fromSet) {
            paramsById.TryFind(unsigned(parameter->nameId));
            paramsById.entries.insert(std::pair<const unsigned int, void*>(parameter->nameId, parameter));
        } else {
            Map<unsigned int, void*>::Iterator found = paramsById.TryFind(unsigned(parameter->nameId));
            if (found.valid) {
                Graphics::MaterialArtParameter* obj = (Graphics::MaterialArtParameter*)paramsById.ValueOrDefault(found);
                unsigned index = ((ECBase::ECDynArray<unsigned int>*)&params)->IndexOf((const unsigned int&)obj);
                ((ECBase::ECDynArray<void*>*)&params)->RemoveAt(index);
                paramsById.entries.erase(*(Map<unsigned int, void*>::Tree::iterator*)&found.it);
                if (obj != 0) {
                    delete obj;
                }
            }
        }
        ((std::vector<unsigned int>&)params).push_back((const unsigned int&)parameter);
    }
}

// FUNCTION: 0x0050BE00
void Graphics::MaterialPassTemp::AddInternalParam(MaterialParam* parameter, bool fromSet)
{
    if (parameter != 0) {
        if (fromSet) {
            paramsById.TryFind(unsigned(parameter->nameId));
            paramsById.entries.insert(std::pair<const unsigned int, void*>(parameter->nameId, parameter));
        } else {
            Map<unsigned int, void*>::Iterator found = paramsById.TryFind(unsigned(parameter->nameId));
            if (found.valid) {
                MaterialParam* value = (MaterialParam*)paramsById.ValueOrDefault(found);
                unsigned int idx = internalParams.IndexOf(value);
                ((ECBase::ECDynArray<void*>*)&internalParams)->RemoveAt(idx);
                paramsById.entries.erase(*(Map<unsigned int, void*>::Tree::iterator*)&found.it);
                if (value != 0) {
                    delete value;
                }
            }
        }
        internalParams.push_back(parameter);
    }
}

// FUNCTION: 0x0050BEE0
void Graphics::MaterialPassTemp::AddEffectStage(const ECBase::ECString& stage)
{
    effectStages.push_back(stage);
}

// FUNCTION: 0x0050C3F0
Graphics::MaterialPassTemp::MaterialPassTemp() : MaterialBuilderTemp(0x10), params(0), internalParams(0),
    requiredStreams(0), effectStages(0)
{
    pass = 0;
}

// FUNCTION: 0x0050C510
Graphics::MaterialPassTemp::~MaterialPassTemp()
{
}
