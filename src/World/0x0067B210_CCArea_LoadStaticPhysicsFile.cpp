#include <windows.h>
// These headers carry incompatible string stand-ins. Keep the unused FileAccess
// string overload separate; this file uses its void* path constructor.
#define wstring FileAccessWString
#include "ECFileAccess/FileAccess.h"
#undef wstring
#include "Graphics/ISceneInstance.h"

extern unsigned int DAT_00AF0444;
extern int DAT_00AF0458;

class PhysicsScene {
public:
    virtual ~PhysicsScene() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void LoadFromBuffer(void* buf, int flag);  // slot 0x90
};

namespace EC {
class ChunkManager {
public:
    char pad0[0x42C];
    std::wstring layoutName;
    void LoadStatic(void* viewPoint);
};
}

void __cdecl operator_delete(void* p);
void* operator_new(unsigned int size);

class CCArea {
public:
    char pad0[0x62C];
    Graphics::ISceneInstance* scene;
    char pad1[0x658 - 0x630];
    EC::ChunkManager* chunkManager;
    void LoadStaticPhysicsFile(void* position);
};

// FUNCTION: 0x0067B210
void CCArea::LoadStaticPhysicsFile(void* position)
{
    unsigned int size;
    void* volatile pos = position;
    EC::ChunkManager* cm = *(EC::ChunkManager* volatile*)&chunkManager;
    if (cm) {
        if (scene != 0) {
            PhysicsScene* physics = static_cast<PhysicsScene*>(scene->GetPhysicsScene(0));
            if (physics != 0) {
                cm = chunkManager;
                struct ProtectedPath : std::wstring {
                    char gs[0];
                    __forceinline ProtectedPath(const std::wstring& name)
                        : std::wstring(name + L".bin") {}
                } path(cm->layoutName);
                size = 0;
                ECFileAccess::FileAccess file(&path, DAT_00AF0444, DAT_00AF0458, 2);
                if (file.handle != INVALID_HANDLE_VALUE) {

                    file.Read(&size, 4, 1);
                    if (size != 0) {
                        void* buf = operator_new(size);
                        if (buf != 0) {
                            file.Read(buf, 1, size);
                            physics->LoadFromBuffer(buf, 0);
                            operator_delete(buf);
                        }
                    }
                }
            }
        }
        chunkManager->LoadStatic(pos);
    }
}





