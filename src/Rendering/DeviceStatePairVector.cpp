#include "Graphics/MaterialState.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/GraphicsDriver.h"
#include "G2DA.h"
#include <vector>
#include "TexManager/TexturePool.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/Texture2D.h"
#include "Multithreading/ScopedLock.h"

// The standard-library members MaterialState_Rest.cpp and TexturePool.cpp calls out of line (declared there without a body).

// FUNCTION: 0x004F3540 std::vector<Graphics::DeviceStatePair>::operator=
template __declspec(noinline) std::vector<Graphics::DeviceStatePair> &std::vector<Graphics::DeviceStatePair>::operator=(const std::vector<Graphics::DeviceStatePair> &);

template __declspec(noinline) std::vector<TexManager::PoolEntry> &std::vector<TexManager::PoolEntry>::operator=(const std::vector<TexManager::PoolEntry> &);
