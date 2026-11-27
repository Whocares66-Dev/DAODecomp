// Candidate for 0x005733C0
// GraphicsStructures::GraphicsStructuresManager::CreateCrustObject

#include "GraphicsStructures/ConstructCrustObjectTask.h" // verified class header (tools/adopt.py)
#include "Multithreading/ThreadManager.h"
extern unsigned int g_graphicsThreadId;

namespace Multithreading {
unsigned int GetCurrentThreadId();

}

namespace ECMemory {
unsigned int GetCurrentPoolId();
}

namespace Stub {
int ReturnMaxInt();
}

namespace GraphicsStructures {
// The field-setting routine is external to the consolidated task declaration.
class CrustTaskFields : public ConstructCrustObjectTask {
public:
  void SetFields_0x1C_0x58_0x5C_0x60_0x64_0x68_0x6C(void *doneEvent, void *name,
                                                    void *name2, int a3,
                                                    int maxInt, int pool,
                                                    int a4, int a5, int a6);
};
} // namespace GraphicsStructures

namespace Graphics {
class IGraphicsStructuresManager {
public:
};
} // namespace Graphics

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
  virtual ~GraphicsStructuresManager();
  virtual void GetMemoryFootprint(unsigned int *a, unsigned int *b);
  virtual void *CreateObjectFromArgs(void *name, void *name2, int a, int b,
                                     int c, void *name3, void *variant);
  virtual void *CreateObject(void *objectParams);
  virtual void *CreateObjectDirect(void *name, void *objectName, int a3,
                                   int pool, int w1, int w2, int w3,
                                   void *replaceNode, void *variant,
                                   void *lightmaps);
  virtual void *CreateCrustObject(void *name, void *name2, int a3, int a4,
                                  int a5, int a6);
  virtual void *CreateCrustObjectDirect(void *name, void *effectName,
                                        void *target, int a4, int pool, int w1,
                                        int w2, int w3);
};
} // namespace GraphicsStructures

// FUNCTION: 0x005733C0
void *GraphicsStructures::GraphicsStructuresManager::CreateCrustObject(
    void *name, void *name2, int a3, int a4, int a5, int a6) {
  if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
    static Multithreading::Event s_doneEvent(0, 0);
    static ConstructCrustObjectTask s_task;
    s_doneEvent.Reset();
    ((CrustTaskFields &)s_task)
        .SetFields_0x1C_0x58_0x5C_0x60_0x64_0x68_0x6C(
            &s_doneEvent, name, name2, a3, Stub::ReturnMaxInt(),
            ECMemory::GetCurrentPoolId(), a4, a5, a6);
    ((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())
        ->QueueTask((Multithreading::Task *)&s_task, 0);
    s_doneEvent.Wait(0xffffffff);
    return (void *)s_task.unk18;
  }
  return this->CreateCrustObjectDirect(
      name, name2, (void *)a3, Stub::ReturnMaxInt(),
      ECMemory::GetCurrentPoolId(), a4, a5, a6);
}
