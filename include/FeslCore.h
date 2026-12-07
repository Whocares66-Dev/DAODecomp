#pragma once

// Free functions defined in FeslCore.cpp, declared here once for all users.
namespace Fesl
{
class CriticalSection;
} // namespace Fesl
namespace Fesl
{
class TitleParametersImpl;
} // namespace Fesl
struct FeslObject;
class ServiceHubImpl;
namespace eastl
{
struct rbtree_node_base;
} // namespace eastl

::ServiceHubImpl * FUN_0041E250();

void FUN_0042C2D0();

::Fesl::TitleParametersImpl * FUN_0042ECA0(const char *, const char *, const char *, int, int);

int FUN_004310B0(::FeslObject *);

int FUN_0041E7B0(int, int, const char *);

long long FUN_00420BC0(short *, unsigned int);

long long FUN_00420D40();

::Fesl::CriticalSection * FUN_0041E850();

::eastl::rbtree_node_base * FUN_004210E0(::eastl::rbtree_node_base *);
