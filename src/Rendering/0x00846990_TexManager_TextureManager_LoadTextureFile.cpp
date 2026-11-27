#include "TexManager/TextureManager.h"
#include "ECFileAccess/FileAccess.h"

extern ECBase::ECString g_defaultMissingTextureName;
extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

// FUNCTION: 0x00846990
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::LoadTextureFile(ECBase::ECString* path, int flags)
{
    Multithreading::SynchSafePointer<Graphics::Texture> result(0);
    ECFileAccess::FileAccess file(*path, DAT_00AF0444, DAT_00AF0458, 2);
    if (file.handle != (void*)-1) {
        unsigned int size = file.Size();
        unsigned int size2 = file.Size();
        char* buf = new char[size2];
        if (buf != 0 && file.Read(buf, size, 1) == size) {
            switch (GetImageFormat(path)) {
            case 0:
            case 4:
                result = MakeTextureHandle(buf, size, 0, flags);
                break;
            case 1:
                result = LoadTGA(buf, 0, flags);
                break;
            case 2:
            case 3:
                result = LoadWithD3DX(buf, size, 0, flags);
                break;
            default:
                break;
            }
        }
        delete[] buf;
    }
    if (result.target == 0) {
        result = Load(g_defaultMissingTextureName, flags, 0);
    }
    return result;
}
