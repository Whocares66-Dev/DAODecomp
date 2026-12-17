#pragma once

// Free functions defined in FeslCore.cpp, declared here once for all users.
namespace Fesl
{
class CriticalSection;
} // namespace Fesl
namespace Fesl
{
class TitleParameters;
class TitleParametersImpl;
} // namespace Fesl
class ServiceHubImpl;

::ServiceHubImpl *GetServiceHub();

void FUN_0042C2D0();

::Fesl::TitleParametersImpl *FUN_0042ECA0(const char *, const char *, const char *, int, int);

int FUN_004310B0(const ::Fesl::TitleParameters *);

int SubmitTelemetryEvent(int, int, const char *);

long long FUN_00420BC0(const void *, unsigned int);

long long GetTime64();

::Fesl::CriticalSection *GetGlobalCriticalSection();
