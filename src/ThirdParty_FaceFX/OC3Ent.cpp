#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"

namespace OC3Ent
{
namespace Face
{
// FUNCTION: 0x00A09FF0
unsigned char __cdecl FxLoadFromMemory(FxObject *object, void *data, int size, void (*callback)(float), float interval)
{
    if (data)
    {
        FxArchive archive(FxArchiveStoreMemoryNoCopy::Create(data, static_cast<unsigned int>(size)), 0, 0);
        archive.Open();
        if (archive.active)
        {
            archive.SetProgressCallback(callback, interval);
            object->Serialize(archive);
            return 1;
        }
    }
    return 0;
}
} // namespace Face
} // namespace OC3Ent
