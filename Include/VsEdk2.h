#pragma once

#ifdef __cplusplus
// Base.h defines NULL unconditionally. Preserve the STL definition if included first.
#ifdef NULL
#pragma push_macro("NULL")
#undef NULL
#define VSEDK2_RESTORE_NULL
#endif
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
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PrintLib.h>

// Visual Studio generates this GUID from VsEdk2FileGuid for the final image.
extern EFI_GUID gEfiCallerIdGuid;

// Debug SDK only. The message is borrowed for the synchronous call. The sink
// must be safe at the current TPL. Use NULL to detach before its owner exits.
typedef VOID (EFIAPI *VSEDK2_DEBUG_SINK)(UINTN ErrorLevel, CONST CHAR8* Message);
VOID EFIAPI VsEdk2SetDebugSink(VSEDK2_DEBUG_SINK Sink, UINT32 Levels);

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

// Set or replace one callback pair during driver initialization. Both calls
// run once at TPL_NOTIFY with physical addresses, without boot services.
// In VirtualAddressChange, convert driver-owned pointers with EfiConvertPointer.
typedef VOID (EFIAPI *VSEDK2_RUNTIME_NOTIFY)(VOID* Context);
EFI_STATUS EFIAPI VsEdk2SetRuntimeCallbacks(
    IN VSEDK2_RUNTIME_NOTIFY ExitBootServices OPTIONAL,
    IN VSEDK2_RUNTIME_NOTIFY VirtualAddressChange OPTIONAL,
    IN VOID* Context OPTIONAL
);
// EFI_NOT_READY until virtual address conversion has completed.
EFI_STATUS EFIAPI VsEdk2RuntimeConversionStatus(VOID);

// The SDK closes these automatically for unload handlers installed during UefiMain.
EFI_STATUS EFIAPI VsEdk2CloseRuntimeEvents(VOID);
#endif

#ifdef __cplusplus
// Optional platform overrides for std::chrono. Set a known, constant and
// synchronized TSC rate before the first steady_clock read on this image.
EFI_STATUS EFIAPI VsEdk2SetTscFrequency(UINT64 FrequencyHz);

// Supply an EFI_TIME source for system_clock in SMM or standalone MM.
// NULL selects the firmware default. Runtime hooks are reset at ExitBootServices
// and again at virtual address change. An unspecified time zone assumes UTC.
typedef EFI_STATUS (EFIAPI *VSEDK2_TIME_SOURCE)(EFI_TIME* Time);
VOID EFIAPI VsEdk2SetTimeSource(VSEDK2_TIME_SOURCE Source);

// Select an IANA zone for std::chrono::current_zone(). Defaults to Etc/UTC.
EFI_STATUS EFIAPI VsEdk2SetTimeZone(CONST CHAR8* Name);
// After all zone users are quiescent, discard the per-image STL cache.
// Runtime drivers must do this before ExitBootServices if they used the database.
VOID EFIAPI VsEdk2ReleaseTimeZones(VOID);

// Called before the SDK traps on an unrecoverable C++ runtime error.
typedef VOID (EFIAPI *VSEDK2_FAILURE_HANDLER)(CONST CHAR8* Reason);
VOID EFIAPI VsEdk2SetFailureHandler(VSEDK2_FAILURE_HANDLER Handler);
}
#ifdef VSEDK2_RESTORE_NULL
#pragma pop_macro("NULL")
#undef VSEDK2_RESTORE_NULL
#endif
#endif
