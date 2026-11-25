#include "ECBase/ECString.h"
#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "CCArea.h"
#include "EC/ChunkManager.h"

extern unsigned int DAT_00AF0444;
extern int DAT_00AF0458;

// FUNCTION: 0x0067B210
void CCArea::LoadStaticPhysicsFile(void* position)
{
    unsigned int size;
    void* volatile pos = position;
    EC::ChunkManager* cm = *(EC::ChunkManager* volatile*)&chunkManager_658;
    if (cm) {
        if (scene != 0) {
            Physics::IPhysicsScene* physics = static_cast<Physics::IPhysicsScene*>(scene->GetPhysicsScene(0));
            if (physics != 0) {
                cm = chunkManager_658;
                ECBase::ECString path = cm->layoutName + L".bin";
                size = 0;
                ECFileAccess::FileAccess file(path, DAT_00AF0444, DAT_00AF0458, 2);
                if (file.handle != INVALID_HANDLE_VALUE) {
                    file.Read(&size, 4, 1);
                    if (size != 0) {
                        void* buf = ::operator new(size);
                        if (buf != 0) {
                            file.Read(buf, 1, size);
                            physics->LoadStaticPhysics(buf, 0);
                            ::operator delete(buf);
                        }
                    }
                }
            }
        }
        chunkManager_658->LoadStatic(*(const Math::Vector4f*)pos);
    }
}