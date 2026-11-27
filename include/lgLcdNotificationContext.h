#pragma once

#include <windows.h>

struct lgLcdNotificationContext {
  DWORD(WINAPI *notificationCallback)(int, void *, DWORD, DWORD, DWORD, DWORD,
                                      DWORD);
  void *notifyContext;
};
