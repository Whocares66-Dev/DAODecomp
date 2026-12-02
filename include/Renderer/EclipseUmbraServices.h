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
    virtual void error(char *message) = 0;
    virtual void *allocateMemory(unsigned int size) = 0;
    virtual void deallocateMemory(void *block) = 0;
    virtual bool vf10(unsigned int key) = 0; // slot 4: the renderer's CreateQuery
    virtual void vf14(unsigned int key) = 0; // slot 5: the renderer's DestroyQuery
    virtual float getTime();   // slot 6, imported (UMBRA.DLL) thunk 0x00A1C6CC
    virtual void enterMutex(); // slot 7, imported thunk 0x00A1C6D2
    virtual void leaveMutex(); // slot 8, imported thunk 0x00A1C6D8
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
    virtual bool vf10(unsigned int key); // new slot 4, 0x004694F0 (forwards to renderer slot 1)
    virtual void vf14(unsigned int key); // new slot 5, 0x00469500 (forwards to renderer slot 2)
    IUmbraRenderer *renderer;
};
} // namespace Renderer
