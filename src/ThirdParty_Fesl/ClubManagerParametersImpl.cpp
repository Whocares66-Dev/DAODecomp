// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ClubManagerParametersImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include <stdio.h>
#include <string.h>

extern Fesl::AllocatorImpl *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;

namespace Fesl
{

// FUNCTION: 0x0041CC10 Fesl::ClubManagerParameters::`scalar deleting destructor'

// FUNCTION: 0x0041F050
unsigned ClubManagerParametersImpl::GetClubMemberAttributeCount() const
{
    return clubMemberAttributeCount;
}

int ClubManagerParametersImpl::GetMaxMyClubCount() const
{
    return maxMyClubCount;
}

void ClubManagerParametersImpl::SetMaxMyClubCount(int count)
{
    maxMyClubCount = count;
}

// FUNCTION: 0x0041ED50
void ClubManagerParametersImpl::SetClubAttributes(const char **strings, unsigned count)
{
    unsigned i = 0;
    if (clubAttributes && count != clubAttributeCount)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubAttributes, 0);
        clubAttributes = 0;
    }
    if (strings && count > 0)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        clubAttributes = (char **)DAT_00C1D9E0->vf07_Allocate(count * 0x44, 0);
        if (count > 0)
        {

            for (i = 0; i < count; ++i)
            {
                clubAttributes[i] = (char *)clubAttributes + count * 4 + i * 0x40;
                const char *src = strings[i];
                char *dst = clubAttributes[i];
                if (!src)
                    *dst = 0;
                else
                    strncpy(dst, src, 0x40);
            }
        }
    }
    else
        clubAttributes = 0;
    clubAttributeCount = count;
}

// FUNCTION: 0x0041EE30
void ClubManagerParametersImpl::SetClubMemberAttributes(const char **src, unsigned count)
{
    unsigned i = 0;
    if (clubMemberAttributes && count != clubMemberAttributeCount)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubMemberAttributes, 0);
        clubMemberAttributes = 0;
    }
    if (src && count > 0)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        clubMemberAttributes = (char **)DAT_00C1D9E0->vf07_Allocate(count * 68, 0);
        if (i < count)
        {
            unsigned offset = count * 4;
            while (i < count)
            {
                clubMemberAttributes[i] = (char *)clubMemberAttributes + offset;
                const char *s = src[i];
                char *d = clubMemberAttributes[i];
                if (!s)
                    *d = 0;
                else
                    strncpy(d, s, 64);
                ++i;
                offset += 64;
            }
        }
    }
    else
        clubMemberAttributes = 0;
    clubMemberAttributeCount = count;
}

// FUNCTION: 0x0041EF10
void ClubManagerParametersImpl::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  ClubManagerParameters:\n");
    log->Printf(0, "\tmaxMyClubCount %d\n", maxMyClubCount);
    log->Printf(0, "\tclubAttributeCount: %d\n", clubAttributeCount);
    for (unsigned int i = 0; i < clubAttributeCount; i++)
        log->Printf(0, "\t\t%d) clubAttribute Name: \"%s\"\n", i, clubAttributes[i]);
    log->Printf(0, "\tclubMemberAttributeCount: %d\n", clubMemberAttributeCount);
    for (unsigned int i = 0; i < clubMemberAttributeCount; i++)
        log->Printf(0, "\t\t%d) clubMemberAttribute Name: \"%s\"\n", i, clubMemberAttributes[i]);
}

// FUNCTION: 0x0041EFD0
ClubManagerParametersImpl::~ClubManagerParametersImpl() throw()
{
    if (clubAttributes)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubAttributes, 0);
        clubAttributes = 0;
    }
    if (clubMemberAttributes)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(clubMemberAttributes, 0);
        clubMemberAttributes = 0;
    }
}

// FUNCTION: 0x004240C0 Fesl::ClubManagerParametersImpl::`scalar deleting destructor'

} // namespace Fesl
