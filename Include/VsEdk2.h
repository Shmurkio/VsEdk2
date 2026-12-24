#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

#if (defined(VSEDK2_DXE_DRIVER) + defined(VSEDK2_DXE_RUNTIME_DRIVER) + \
     defined(VSEDK2_DXE_SMM_DRIVER) + defined(VSEDK2_MM_STANDALONE)) > 1
#error Select only one VsEdk2 driver type.
#endif

#if defined(VSEDK2_MM_STANDALONE)
#include <StandaloneMmPkg/StandaloneMm.h>
#include <Library/MmServicesTableLib.h>

EFI_STATUS EFIAPI MmMain(
    IN EFI_HANDLE ImageHandle,
    IN EFI_MM_SYSTEM_TABLE *MmSystemTable
);
#else
#include <Uefi.h>
#include <Library/DevicePathLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

EFI_STATUS EFIAPI UefiMain(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
);
#endif

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PrintLib.h>

#if defined(VSEDK2_DXE_DRIVER) || defined(VSEDK2_DXE_RUNTIME_DRIVER)
#include <PiDxe.h>
#include <Library/DxeServicesTableLib.h>
#elif defined(VSEDK2_DXE_SMM_DRIVER)
#include <PiSmm.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/MmServicesTableLib.h>
#endif

#if defined(VSEDK2_DXE_RUNTIME_DRIVER)
#include <Library/UefiRuntimeLib.h>

// Call before returning success from a custom driver unload handler.
EFI_STATUS EFIAPI VsEdk2CloseRuntimeEvents(VOID);
#endif

#ifdef __cplusplus
}
#endif
