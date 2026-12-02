#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Eclipse/DAThreadManager.h"
#include "Multithreading/Thread.h"
#include "Multithreading/TaskQueue.h"
#include "Stub.h"
#undef Yield

// The standard-library members ThreadManager.cpp calls out of line (declared there without a body).

typedef std::deque<Multithreading::Task *> TaskQueue;
typedef std::map<unsigned int, Multithreading::TaskDeque, std::greater<unsigned int> > TaskMap;

// FUNCTION: 0x004BCD10 std::deque<Multithreading::Task *>::push_back
template __declspec(noinline) void TaskQueue::push_back(Multithreading::Task *const &);

// FUNCTION: 0x004BE470 std::map<unsigned int,Multithreading::TaskDeque>::operator[]
template __declspec(noinline) Multithreading::TaskDeque &TaskMap::operator[](const unsigned int &);
