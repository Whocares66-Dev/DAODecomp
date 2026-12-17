#pragma once

class AMDMultiGPU
{
  public:
    static int GetGPUCount();

  private:
    static int IsWindowsVistaOrLater();               // 0x00A1E260
    static int QueryGPUCountViaEscape(int *gpuCount); // 0x00A1E3D0
    static int EnumerateAdapters(int *gpuCount);      // 0x00A1E480
};
