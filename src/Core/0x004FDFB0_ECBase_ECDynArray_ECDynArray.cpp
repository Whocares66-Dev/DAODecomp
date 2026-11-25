// ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >'s count constructor (MaterialShaderManager's
// constructor 0x004FE020 builds its shader lists with it), the header's template body instantiated here.
#include "Graphics/MaterialShader.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004FDFB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::ECDynArray
template ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::ECDynArray(unsigned int);
