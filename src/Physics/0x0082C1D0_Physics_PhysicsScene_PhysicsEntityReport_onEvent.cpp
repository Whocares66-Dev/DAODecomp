#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <vector>
namespace Physics { namespace PhysicsScene {
template<class T> class PhysicsEntityReport {
public:
 virtual bool onEvent(unsigned count, T* items);
 virtual ~PhysicsEntityReport();
 virtual unsigned GetObjectId(T item);
 std::vector<T> data;
 std::vector<unsigned>* unk14;
};
}}
// FUNCTION: 0x0082C1D0
bool Physics::PhysicsScene::PhysicsEntityReport<unsigned>::onEvent(unsigned count, unsigned* items) {
 for (unsigned i = 0; i < count; ++i) {
  bool found = false;
  if (unk14) {
   unsigned id = GetObjectId(items[i]);
   for (std::vector<unsigned>::iterator it = unk14->begin(); it != unk14->end(); ++it)
    if (id == *it) found = true;
  }
  if (!found) data.push_back(items[i]);

 }
 return true;
}


