// The original translation unit of the object 0x00844F10..0x00844F30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "TexManager/PendingLoads.h"
#include "TexManager/TextureManager.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/Texture.h"
#include "Graphics/Texture2D.h"
#include "Graphics.h"
#include "Multithreading/ScopedLock.h"
#include "Resource.h"
#include "Renderer/ScaleformRenderer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "TexManager/TexturePool.h"
#include "TexManager/DDSResourceHelper.h"
#include "ECFileAccess/FileAccess.h"

namespace TexManager
{
struct DDSFileHeader;

void *MakeTexture(const DDSFileHeader *header, const void *data, Graphics::GraphicsDriver *driver, int flags);

Graphics::Texture2D *CreateTextureFromTGA(void *header, Graphics::GraphicsDriver *driver);

} // namespace TexManager

typedef TexManager::TextureManager::TexturePtr SSP;

typedef TexManager::TextureManager::TextureMap TextureMap;

template <> __declspec(noinline) void TextureMap::Map::_Mybase::const_iterator::_Inc()
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    if (_Isnil(_Ptr))
    {
        _SCL_SECURE_OUT_OF_RANGE;
    }
    else if (!_Isnil(_Right(_Ptr)))
    {
        _Ptr = _Min(_Right(_Ptr));
    }
    else
    {
        _Nodeptr parent;
        while (!_Isnil(parent = _Parent(_Ptr)) && _Ptr == _Right(parent))
        {
            _Ptr = parent;
        }
        _Ptr = parent;
    }
}

template <> inline __declspec(noinline) bool SSP::operator==(const SSP &other) const
{
    return target == other.target;
}

static __forceinline void BeginTextureMap(const TextureMap &textures, TextureMap::Iterator &entry)
{
    if (textures.map.size() == 0)
    {
        entry.valid = false;
    }
    else
    {
        entry.it = textures.map.begin();
        entry.valid = true;
    }
}

extern ECBase::ECString g_defaultMissingTextureName;

extern ECBase::ECString g_emptyString;

extern ECBase::ECString g_ddsExtension;

extern int g_textureQuality;

extern unsigned char g_textureManagerCreated;

extern Eclipse::IGraphicsInternal *g_graphics;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

extern const unsigned int DAT_00AF046C;

// From src/Rendering/0x00844F10_TexManager_TextureManager_DestroyInstance.cpp
// FUNCTION: 0x00844F10
void TexManager::TextureManager::DestroyInstance()
{
    if (s_instance != 0)
    {
        delete s_instance;
        s_instance = 0;
    }
}
