/* This file is auto-generated, do not edit. */
#include "unix_private.h"

#if 0
#pragma makedep unix
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_CommitWorkingCopy( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_CommitWorkingCopy_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_CommitWorkingCopy_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->CommitWorkingCopy( params->configFile, params->bSaveSetupStandingUsingStanding );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_CommitWorkingCopy( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_CommitWorkingCopy_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_CommitWorkingCopy_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->CommitWorkingCopy( params->configFile, params->bSaveSetupStandingUsingStanding );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_RevertWorkingCopy( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_RevertWorkingCopy_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_RevertWorkingCopy_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->RevertWorkingCopy(  );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_RevertWorkingCopy( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_RevertWorkingCopy_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_RevertWorkingCopy_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->RevertWorkingCopy(  );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaSize( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaSize_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaSize_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingPlayAreaSize( params->pSizeX, params->pSizeZ );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaSize( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaSize_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaSize_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingPlayAreaSize( params->pSizeX, params->pSizeZ );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaRect( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaRect_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaRect_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingPlayAreaRect( params->rect );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaRect( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaRect_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingPlayAreaRect_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingPlayAreaRect( params->rect );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingCollisionBoundsInfo( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingCollisionBoundsInfo_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingCollisionBoundsInfo_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingCollisionBoundsInfo( params->pQuadsBuffer, params->punQuadsCount );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingCollisionBoundsInfo( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingCollisionBoundsInfo_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingCollisionBoundsInfo_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingCollisionBoundsInfo( params->pQuadsBuffer, params->punQuadsCount );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveCollisionBoundsInfo( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveCollisionBoundsInfo_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveCollisionBoundsInfo_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetLiveCollisionBoundsInfo( params->pQuadsBuffer, params->punQuadsCount );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveCollisionBoundsInfo( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveCollisionBoundsInfo_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveCollisionBoundsInfo_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetLiveCollisionBoundsInfo( params->pQuadsBuffer, params->punQuadsCount );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingSeatedZeroPoseToRawTrackingPose( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingSeatedZeroPoseToRawTrackingPose_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingSeatedZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingSeatedZeroPoseToRawTrackingPose( params->pmatSeatedZeroPoseToRawTrackingPose );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingSeatedZeroPoseToRawTrackingPose( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingSeatedZeroPoseToRawTrackingPose_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingSeatedZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingSeatedZeroPoseToRawTrackingPose( params->pmatSeatedZeroPoseToRawTrackingPose );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingStandingZeroPoseToRawTrackingPose( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingStandingZeroPoseToRawTrackingPose_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingStandingZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingStandingZeroPoseToRawTrackingPose( params->pmatStandingZeroPoseToRawTrackingPose );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingStandingZeroPoseToRawTrackingPose( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingStandingZeroPoseToRawTrackingPose_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetWorkingStandingZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetWorkingStandingZeroPoseToRawTrackingPose( params->pmatStandingZeroPoseToRawTrackingPose );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPlayAreaSize( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPlayAreaSize_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPlayAreaSize_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingPlayAreaSize( params->sizeX, params->sizeZ );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPlayAreaSize( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPlayAreaSize_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPlayAreaSize_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingPlayAreaSize( params->sizeX, params->sizeZ );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingCollisionBoundsInfo( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingCollisionBoundsInfo_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingCollisionBoundsInfo_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingCollisionBoundsInfo( params->pQuadsBuffer, params->unQuadsCount );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingCollisionBoundsInfo( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingCollisionBoundsInfo_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingCollisionBoundsInfo_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingCollisionBoundsInfo( params->pQuadsBuffer, params->unQuadsCount );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPerimeter( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPerimeter_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPerimeter_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingPerimeter( params->pPointBuffer, params->unPointCount );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPerimeter( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPerimeter_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingPerimeter_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingPerimeter( params->pPointBuffer, params->unPointCount );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSeatedZeroPoseToRawTrackingPose( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSeatedZeroPoseToRawTrackingPose_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSeatedZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingSeatedZeroPoseToRawTrackingPose( params->pMatSeatedZeroPoseToRawTrackingPose );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSeatedZeroPoseToRawTrackingPose( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSeatedZeroPoseToRawTrackingPose_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSeatedZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingSeatedZeroPoseToRawTrackingPose( params->pMatSeatedZeroPoseToRawTrackingPose );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingStandingZeroPoseToRawTrackingPose( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingStandingZeroPoseToRawTrackingPose_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingStandingZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingStandingZeroPoseToRawTrackingPose( params->pMatStandingZeroPoseToRawTrackingPose );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingStandingZeroPoseToRawTrackingPose( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingStandingZeroPoseToRawTrackingPose_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingStandingZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingStandingZeroPoseToRawTrackingPose( params->pMatStandingZeroPoseToRawTrackingPose );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSetupStandingZeroPoseToRawTrackingPose( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSetupStandingZeroPoseToRawTrackingPose_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSetupStandingZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingSetupStandingZeroPoseToRawTrackingPose( params->pMatSetupStandingZeroPoseToRawTrackingPose );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSetupStandingZeroPoseToRawTrackingPose( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSetupStandingZeroPoseToRawTrackingPose_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_SetWorkingSetupStandingZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->SetWorkingSetupStandingZeroPoseToRawTrackingPose( params->pMatSetupStandingZeroPoseToRawTrackingPose );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_ReloadFromDisk( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_ReloadFromDisk_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_ReloadFromDisk_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->ReloadFromDisk( params->configFile );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ReloadFromDisk( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ReloadFromDisk_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ReloadFromDisk_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->ReloadFromDisk( params->configFile );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveSeatedZeroPoseToRawTrackingPose( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveSeatedZeroPoseToRawTrackingPose_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveSeatedZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetLiveSeatedZeroPoseToRawTrackingPose( params->pmatSeatedZeroPoseToRawTrackingPose );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveSeatedZeroPoseToRawTrackingPose( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveSeatedZeroPoseToRawTrackingPose_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_GetLiveSeatedZeroPoseToRawTrackingPose_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->GetLiveSeatedZeroPoseToRawTrackingPose( params->pmatSeatedZeroPoseToRawTrackingPose );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_ExportLiveToBuffer( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_ExportLiveToBuffer_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_ExportLiveToBuffer_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->ExportLiveToBuffer( params->pBuffer, params->pnBufferLength, params->bSaveSetupStandingUsingStanding );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ExportLiveToBuffer( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ExportLiveToBuffer_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ExportLiveToBuffer_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->ExportLiveToBuffer( params->pBuffer, params->pnBufferLength, params->bSaveSetupStandingUsingStanding );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_ImportFromBufferToWorking( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_ImportFromBufferToWorking_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_ImportFromBufferToWorking_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->ImportFromBufferToWorking( params->pBuffer, params->nImportFlags );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ImportFromBufferToWorking( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ImportFromBufferToWorking_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ImportFromBufferToWorking_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    params->_ret = iface->ImportFromBufferToWorking( params->pBuffer, params->nImportFlags );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_ShowWorkingSetPreview( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_ShowWorkingSetPreview_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_ShowWorkingSetPreview_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->ShowWorkingSetPreview(  );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ShowWorkingSetPreview( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ShowWorkingSetPreview_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_ShowWorkingSetPreview_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->ShowWorkingSetPreview(  );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_HideWorkingSetPreview( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_HideWorkingSetPreview_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_HideWorkingSetPreview_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->HideWorkingSetPreview(  );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_HideWorkingSetPreview( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_HideWorkingSetPreview_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_HideWorkingSetPreview_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->HideWorkingSetPreview(  );
    return 0;
}
#endif

NTSTATUS IVRChaperoneSetup_IVRChaperoneSetup_007_RoomSetupStarting( void *args )
{
    struct IVRChaperoneSetup_IVRChaperoneSetup_007_RoomSetupStarting_params *params = (struct IVRChaperoneSetup_IVRChaperoneSetup_007_RoomSetupStarting_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->RoomSetupStarting(  );
    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
NTSTATUS wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_RoomSetupStarting( void *args )
{
    struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_RoomSetupStarting_params *params = (struct wow64_IVRChaperoneSetup_IVRChaperoneSetup_007_RoomSetupStarting_params *)args;
    struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *iface = (struct u_IVRChaperoneSetup_IVRChaperoneSetup_007 *)params->u_iface;
    iface->RoomSetupStarting(  );
    return 0;
}
#endif

