/* This file is auto-generated, do not edit. */
#include <stdarg.h>
#include <stdint.h>

#include "vrclient_private.h"

#include "flatapi.h"

WINE_DEFAULT_DEBUG_CHANNEL(vrclient);

DEFINE_THISCALL_WRAPPER(winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions, 20)
DEFINE_THISCALL_WRAPPER(winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions, 20)

int8_t __thiscall winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions(struct w_iface *_this, uint32_t type, uint32_t unBufferSize, char *pchValue, uint32_t *unRequiredSize)
{
    struct IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions_params params =
    {
        .u_iface = _this->u_iface,
        .type = type,
        .unBufferSize = unBufferSize,
        .pchValue = pchValue,
        .unRequiredSize = unRequiredSize,
    };
    TRACE("%p\n", _this);
    VRCLIENT_CALL( IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions, &params );
    return params._ret;
}

int8_t __thiscall winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions(struct w_iface *_this, uint32_t type, uint32_t unBufferSize, char *pchValue, uint32_t *unRequiredSize)
{
    struct IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions_params params =
    {
        .u_iface = _this->u_iface,
        .type = type,
        .unBufferSize = unBufferSize,
        .pchValue = pchValue,
        .unRequiredSize = unRequiredSize,
    };
    TRACE("%p\n", _this);
    VRCLIENT_CALL( IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions, &params );
    return params._ret;
}

extern vtable_ptr winIVRRuntimeInformation_IVRRuntimeInformation_001_vtable;

DEFINE_RTTI_DATA0(winIVRRuntimeInformation_IVRRuntimeInformation_001, 0, ".?AVIVRRuntimeInformation@@")

__ASM_BLOCK_BEGIN(winIVRRuntimeInformation_IVRRuntimeInformation_001_vtables)
    __ASM_VTABLE(winIVRRuntimeInformation_IVRRuntimeInformation_001,
        VTABLE_ADD_FUNC(winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions)
        VTABLE_ADD_FUNC(winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions)
    );
__ASM_BLOCK_END

struct w_iface *create_winIVRRuntimeInformation_IVRRuntimeInformation_001( struct u_iface u_iface )
{
    struct w_iface *r = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*r));
    TRACE("-> %p\n", r);
    r->vtable = &winIVRRuntimeInformation_IVRRuntimeInformation_001_vtable;
    r->u_iface = u_iface;
    return r;
}

void destroy_winIVRRuntimeInformation_IVRRuntimeInformation_001(struct w_iface *object)
{
    TRACE("%p\n", object);
    HeapFree(GetProcessHeap(), 0, object);
}

struct w_iface *create_winIVRRuntimeInformation_IVRRuntimeInformation_001_FnTable( struct u_iface u_iface )
{
    struct w_iface *r = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*r));
    struct thunk *thunks = alloc_thunks(2);
    struct thunk **vtable = HeapAlloc(GetProcessHeap(), 0, 2 * sizeof(*vtable));
    int i;

    TRACE("-> %p, vtable %p, thunks %p\n", r, vtable, thunks);
    init_thunk(&thunks[0], r, winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions, 4, FALSE, FALSE);
    init_thunk(&thunks[1], r, winIVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions, 4, FALSE, FALSE);
    for (i = 0; i < 2; i++)
        vtable[i] = &thunks[i];
    r->u_iface = u_iface;
    r->vtable = (void *)vtable;
    return r;
}

void destroy_winIVRRuntimeInformation_IVRRuntimeInformation_001_FnTable(struct w_iface *object)
{
    TRACE("%p\n", object);
    VirtualFree(object->vtable[0], 0, MEM_RELEASE);
    HeapFree(GetProcessHeap(), 0, object->vtable);
    HeapFree(GetProcessHeap(), 0, object);
}

void init_winIVRRuntimeInformation_rtti( char *base )
{
#if defined(__x86_64__) || defined(__aarch64__)
    init_winIVRRuntimeInformation_IVRRuntimeInformation_001_rtti( base );
#endif /* defined(__x86_64__) || defined(__aarch64__) */
}
