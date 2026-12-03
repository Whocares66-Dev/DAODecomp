// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "DirtySDK/TagField.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/DomainPartition.h"
#include <stdio.h>
#include <string.h>

// FUNCTION: 0x0041E010
void Fesl::DomainPartition::FUN_0041E010(char *out)
{
    char *p = components[0];
    struct
    {
        int data[9];
    } storage;
    char *buf = (char *)&storage;
    *out = 0;
    if (*p)
    {
        sprintf(buf, "/%s", p);
        strcat(out, buf);
        if (p[0x21])
        {
            sprintf(buf, "/%s", p + 0x21);
            strcat(out, buf);
            if (p[0x42])
            {
                sprintf(buf, "/%s", p + 0x42);
                strcat(out, buf);
            }
        }
    }
}

#pragma pack(push, 1)
struct ComponentBuffer
{
    char first;
    int words[8];
};
#pragma pack(pop)

// FUNCTION: 0x00422CF0
void FUN_00422CF0(Fesl::DomainPartition *out, Fesl::TxnPacket *fields)
{
    ComponentBuffer a = {0}, b = {0}, c = {0};
    unsigned char *p = fields->FUN_0041FC40("domainPartition.domain");
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(&a), 33, (unsigned char *)"");
    else
        a.first = 0;
    p = fields->FUN_0041FC40("domainPartition.subDomain");
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(&b), 33, (unsigned char *)"");
    else
        b.first = 0;
    p = fields->FUN_0041FC40("domainPartition.Key");
    if (p)
        DirtySDK::TagFieldGetString(p, reinterpret_cast<unsigned char *>(&c), 33, (unsigned char *)"");
    else
        c.first = 0;
    strncpy(out->components[0], &a.first, 33);
    strncpy(out->components[1], &b.first, 33);
    strncpy(out->components[2], &c.first, 33);
}

// FUNCTION: 0x00422E30
void Fesl::DomainPartition::FUN_00422E30(const char *path) throw()
{
    char *self = components[0];
    int buffer[25];
    if (!path)
        return;
    if (*path != '/')
    {
        if (!*path)
        {
            self[0] = 0;
            self[33] = 0;
            self[66] = 0;
        }
        return;
    }
    strncpy(reinterpret_cast<char *>(buffer), path, 100);
    char *a = strtok(reinterpret_cast<char *>(buffer), "/");
    if (!a)
        a = "";
    char *b = strtok(0, "/");
    if (!b)
        b = "";
    char *c = strtok(0, "/");
    if (!c)
        c = "";
    if (!a)
        self[0] = 0;
    else
        strncpy(self, a, 33);
    char *d = self + 33;
    if (!b)
        *d = 0;
    else
        strncpy(d, b, 33);
    d = self + 66;
    if (!c)
        *d = 0;
    else
        strncpy(d, c, 33);
}
