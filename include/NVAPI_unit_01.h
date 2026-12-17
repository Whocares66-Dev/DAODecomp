#pragma once

// Free functions defined in NVAPI_unit_01.cpp, declared here once for all users.
int NvAPI_GetErrorMessage(int, char *);

int NvAPI_Initialize();

int NvAPI_D3D_RegisterApp(void *, unsigned int);

int NvAPI_EnumLogicalGPUs(void *, unsigned int *);

int NvAPI_EnumPhysicalGPUs(void *, unsigned int *);

int NvAPI_D3D_GetCurrentSLIState(void *, void *);

int NvAPI_D3D9_QueryAAOverrideMode(void *, int *, int *, int *);
