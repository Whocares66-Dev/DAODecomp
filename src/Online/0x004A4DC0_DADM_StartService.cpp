#include <windows.h>
#undef StartService
class Stub { public: static bool ReturnFalse(); };
class EngineServices { public: static int Get(); static void* GetLog(); };
class ECLog { public: static void Log(void*, const wchar_t*, int, unsigned short, const wchar_t*, ...); };
class DADM { public: bool StartService(); };
#define LOG(line, ...) if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\DADM.cpp", line, 14, __VA_ARGS__)
// FUNCTION: 0x004A4DC0
bool DADM::StartService() {
 SC_HANDLE manager = OpenSCManagerW(0, 0, 0x20015);
 if (!manager) { LOG(0x6c4, L"OpenSCManager failed (%d)", GetLastError()); return false; }
 SC_HANDLE service = OpenServiceW(manager, L"DAUpdaterSvc", 0x20015);
 if (!service) { LOG(0x6ce, L"OpenService failed (%d)", GetLastError()); CloseServiceHandle(manager); return false; }
 SERVICE_STATUS_PROCESS status; DWORD needed;
 if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) { LOG(0x6dc, L"QueryServiceStatusEx failed (%d)", GetLastError()); CloseServiceHandle(service); CloseServiceHandle(manager); return false; }
 if (status.dwCurrentState != SERVICE_STOPPED) {
  if (status.dwCurrentState != SERVICE_STOP_PENDING) { LOG(0x6e5, L"Cannot start the service because it is already running"); CloseServiceHandle(service); CloseServiceHandle(manager); return true; }
  do {
   DWORD start = GetTickCount(); DWORD checkpoint = status.dwCheckPoint; DWORD wait = status.dwWaitHint / 10;
   if (wait < 1000) wait = 1000; else if (wait > 10000) wait = 10000;
   Sleep(wait);
   if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) { LOG(0x70d, L"QueryServiceStatusEx failed (%d)", GetLastError()); CloseServiceHandle(service); CloseServiceHandle(manager); return false; }
   if (status.dwCheckPoint > checkpoint) { start = GetTickCount(); checkpoint = status.dwCheckPoint; }
   else if (GetTickCount() - start > status.dwWaitHint) { LOG(0x71d, L"Timeout waiting for service to stop"); CloseServiceHandle(service); CloseServiceHandle(manager); return false; }
  } while (status.dwCurrentState == SERVICE_STOP_PENDING);
 }
 if (!StartServiceW(service, 0, 0)) { LOG(0x72a, L"StartService failed (%d)", GetLastError()); CloseServiceHandle(service); CloseServiceHandle(manager); return false; }
 LOG(0x731, L"Service start pending...");
 if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) { LOG(0x73b, L"QueryServiceStatusEx failed (%d)", GetLastError()); CloseServiceHandle(service); CloseServiceHandle(manager); return false; }
 DWORD start = GetTickCount(); DWORD checkpoint = status.dwCheckPoint;
 while (status.dwCurrentState == SERVICE_START_PENDING) {
  DWORD wait = status.dwWaitHint / 10; if (wait < 1000) wait = 1000; else if (wait > 10000) wait = 10000;
  Sleep(wait);
  if (!QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE*)&status, sizeof(status), &needed)) { LOG(0x75e, L"QueryServiceStatusEx failed (%d)", GetLastError()); break; }
  if (status.dwCheckPoint > checkpoint) { start = GetTickCount(); checkpoint = status.dwCheckPoint; }
  else if (GetTickCount() - start > status.dwWaitHint) break;
 }
 bool result = false;
 if (status.dwCurrentState == SERVICE_RUNNING) { LOG(0x777, L"Service started successfully."); result = true; }
 else { LOG(0x780, L"Service not started. Current State: %d - Exit Code: %d - Check Point: %d - Wait Hint: %d", status.dwCurrentState, status.dwWin32ExitCode, status.dwCheckPoint, status.dwWaitHint); }
 CloseServiceHandle(service); CloseServiceHandle(manager); return result;
}

