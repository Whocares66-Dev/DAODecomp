#include <vector>
#include "Multithreading/ScopedLock.h"
namespace Multithreading {
class SynchSafeDeleteQueue {
public:
 std::vector<void*> queue;
 Mutex drainMutex;
 Mutex addMutex;
 unsigned char flag;
 void Remove(void* p);
};
}
// FUNCTION: 0x004CAAE0
void Multithreading::SynchSafeDeleteQueue::Remove(void* p) {
 if (flag != 1) {
  ScopedLock lock(&addMutex, false);
  lock.Lock(-1);
  unsigned int i = 0;
  for (; i < queue.size(); ++i) {
   if (queue[i] == p) break;
  }
  if (i < queue.size()) queue.erase(queue.begin() + i, queue.begin() + i + 1);
  lock.Unlock();
 }
}

