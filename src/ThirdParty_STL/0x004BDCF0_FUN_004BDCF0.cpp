#include <map>
#include <string>
namespace Multithreading {
struct Mutex { char pad[0x20]; ~Mutex(); };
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
