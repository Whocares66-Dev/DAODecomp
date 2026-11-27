#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace NXU {
class NxuPhysicsCollection;
class NxuPhysicsExport {
public:
  NxuPhysicsExport(NxuPhysicsCollection *);
  ~NxuPhysicsExport();
  bool Write(NxActor *, const char *, const char *);

private:
  int unk0;
};
const char *getGlobalString(const char *);
bool addActor(NxuPhysicsCollection *, NxActor *, const char *, const char *);
} // namespace NXU
// FUNCTION: 0x008B5A10
bool NXU::addActor(NxuPhysicsCollection *collection, NxActor *actor,
                   const char *name, const char *userProperties) {
  NxuPhysicsExport exporter(collection);
  return exporter.Write(actor, getGlobalString(name),
                        getGlobalString(userProperties));
}
