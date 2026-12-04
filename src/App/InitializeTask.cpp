#include "Eclipse/InitializeTask.h"

#include "Multithreading/ThreadManager.h"

#include "Eclipse/UpdateTask.h"

#include "ECLog.h"
#include "EclipseGame.h"
#include "EngineServices.h"
#include "Eclipse/IPlatform.h"

bool IsLogSuppressed();

inline Eclipse::InitializeTask::InitializeTask() : Multithreading::Task(1)
{
}

// From src/App/0x004027A0_Eclipse_InitializeTask_GetName.cpp
// FUNCTION: 0x004027A0
const wchar_t *Eclipse::InitializeTask::GetName()
{
    return L"InitializeTask";
}
