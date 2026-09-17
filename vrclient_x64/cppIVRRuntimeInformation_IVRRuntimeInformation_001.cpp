/* This file is auto-generated, do not edit. */
#include "unix_private.h"

#if 0
#pragma makedep unix
#endif

NTSTATUS IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions( void *args )
{
    struct IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions_params *params = (struct IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions_params *)args;
    struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *iface = (struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *)params->u_iface;
    params->_ret = iface->GetRequestedVulkanInstanceExtensions( params->type, params->unBufferSize, params->pchValue, params->unRequiredSize );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions( void *args )
{
    struct wow64_IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions_params *params = (struct wow64_IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanInstanceExtensions_params *)args;
    struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *iface = (struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *)params->u_iface;
    params->_ret = iface->GetRequestedVulkanInstanceExtensions( params->type, params->unBufferSize, params->pchValue, params->unRequiredSize );
    return 0;
}
#endif

NTSTATUS IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions( void *args )
{
    struct IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions_params *params = (struct IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions_params *)args;
    struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *iface = (struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *)params->u_iface;
    params->_ret = iface->GetRequestedVulkanDeviceExtensions( params->type, params->unBufferSize, params->pchValue, params->unRequiredSize );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions( void *args )
{
    struct wow64_IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions_params *params = (struct wow64_IVRRuntimeInformation_IVRRuntimeInformation_001_GetRequestedVulkanDeviceExtensions_params *)args;
    struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *iface = (struct u_IVRRuntimeInformation_IVRRuntimeInformation_001 *)params->u_iface;
    params->_ret = iface->GetRequestedVulkanDeviceExtensions( params->type, params->unBufferSize, params->pchValue, params->unRequiredSize );
    return 0;
}
#endif

