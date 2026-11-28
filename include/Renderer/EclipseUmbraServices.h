#pragma once

#include <stddef.h>

namespace Renderer
{
class IUmbraRenderer;
}

namespace Umbra
{
namespace LibraryDefs
{
class Services
{
  public:
    Services(); // 0x00A1C6C6 (imported)
    virtual ~Services();
};
} // namespace LibraryDefs
} // namespace Umbra

namespace Renderer
{
class EclipseUmbraServices : public Umbra::LibraryDefs::Services
{
  public:
    explicit EclipseUmbraServices(IUmbraRenderer *driverRenderer = 0) : renderer(driverRenderer)
    {
    }
    virtual ~EclipseUmbraServices()
    {
    } // slot 0, 0x0045B0D0
    virtual void error(char *message);                                         // new slot 1, matched, 0x00469470
    virtual void *allocateMemory(unsigned int size);                           // new slot 2, matched, 0x004694C0
    virtual void deallocateMemory(void *block);                                // new slot 3, matched, 0x004694E0
    virtual void vf10();                                                       /* new slot 4, not yet matched */
    virtual void vf14();                                                       /* new slot 5, not yet matched */
    virtual /*?*/ void getTime(/* signature not read: see the disassembly */); /* new slot 6, not
                                                                                  yet matched */
    virtual /*?*/ void enterMutex(
        /* signature not read: see the disassembly */); /* new slot 7, not yet
                                                           matched */
    virtual /*?*/ void leaveMutex(
        /* signature not read: see the disassembly */); /* new slot 8, not yet
                                                           matched */
    IUmbraRenderer *renderer;
};
} // namespace Renderer
