#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

struct Semaphore { int value; Semaphore(int, int); ~Semaphore(); };
}
namespace std {
struct Node { Node* left; Node* parent; Node* right; char pad[0x19]; char isnil; };
template<class T> struct _Tree {
 int unk0; Node* head; int size;
 Node* _Buynode();
 _Tree() { head = _Buynode(); head->isnil = 1; head->parent = head; head->left = head; head->right = head; size = 0; }
};
}
struct Unnamed_004BDE40 {
 Multithreading::Mutex mutex;
 Multithreading::Semaphore semaphore;
 std::_Tree<int> tree;
 Unnamed_004BDE40();
};
// Initializes a mutex, semaphore, and empty tree.
// FUNCTION: 0x004BDE40
Unnamed_004BDE40::Unnamed_004BDE40() : mutex(true, 8), semaphore(0, 0x7fffffff) {}


