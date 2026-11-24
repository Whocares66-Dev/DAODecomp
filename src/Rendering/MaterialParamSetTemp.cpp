#include "Graphics/MaterialParamSetTemp.h"
#include "Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialInternalParamTemp.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte elements)
namespace std {
template<> void vector<Graphics::MaterialBuilderTemp*>::push_back(Graphics::MaterialBuilderTemp* const& value);
}

class Core {
public:
    template<class T> void VectorClear(int c);  // 0x0086B9A0 (folded)
};

// FUNCTION: 0x0050A140
void Graphics::MaterialParamSetTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    while (attributes[i] != 0) {
        if (_wcsicmp(attributes[i], L"Name") == 0) {
            name.Assign(attributes[i + 1]);
        }
        i += 2;
    }
}

// FUNCTION: 0x0050BEF0
void Graphics::MaterialParamSetTemp::CreateInternalParams(ECBase::ECDynArray<void*>* out)
{
    for (ECBase::ECDynArray<MaterialBuilderTemp*>::iterator it = internalParams.begin(); it != internalParams.end(); ++it) {
        out->push_back(((MaterialInternalParamTemp*)*it)->CreateParam());
    }
}

// FUNCTION: 0x0050BFB0
void Graphics::MaterialParamSetTemp::CreateParams(ECBase::ECDynArray<void*>* out)
{
    for (ECBase::ECDynArray<MaterialBuilderTemp*>::iterator it = artParams.begin(); it != artParams.end(); ++it) {
        out->push_back(((MaterialParamTemp*)*it)->CreateArt());
    }
}

// FUNCTION: 0x0050C290
Graphics::MaterialParamSetTemp::MaterialParamSetTemp() : MaterialBuilderTemp(0x1000)
{
}

// FUNCTION: 0x0050C310
Graphics::MaterialParamSetTemp::~MaterialParamSetTemp()
{
    MaterialBuilderTemp** last;
    MaterialBuilderTemp** first;
    artParams.GetRange(&first, &last);
    MaterialBuilderTemp** p = *(MaterialBuilderTemp** volatile*)&first;
    MaterialBuilderTemp** end = last;
    for (; p < end; ++p) { delete *p; }
    ((Core*)&artParams)->VectorClear<unsigned int>(0);
}

// FUNCTION: 0x0050C3E0
void Graphics::MaterialParamSetTemp::AddInternalParam(unsigned int child)
{
    internalParams.push_back(reinterpret_cast<MaterialBuilderTemp* const&>(child));
}
