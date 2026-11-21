#include <map>
#include <string>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

struct Semaphore { char pad[4]; ~Semaphore(); };
}
typedef struct {
 Multithreading::Mutex mutex;
 Multithreading::Semaphore semaphore;
 std::map<std::wstring, std::wstring> map;
} Object;
// Destroys the map, semaphore, and mutex.
// FUNCTION: 0x004BDCF0 Object::~Object
void destroy(Object* p) { p->~Object(); }
