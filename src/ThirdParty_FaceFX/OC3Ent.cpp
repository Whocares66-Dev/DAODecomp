#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"

namespace OC3Ent
{
namespace Face
{
// FUNCTION: 0x00A09FF0
bool __cdecl FxLoadFromMemory(FxObject *object, unsigned size, unsigned *data, int callback, float interval)
{
    if (size)
    {
        FxArchive archive(FxArchiveStoreMemoryNoCopy::FUN_00A1C490(size, data), 0, 0);
        archive.Open();
        if (archive.active)
        {
            archive.FUN_00A0DE80(reinterpret_cast<void (*)(float)>(callback), interval);
            object->Serialize(archive);
            return true;
        }
    }
    return false;
}
} // namespace Face
} // namespace OC3Ent
