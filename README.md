# VsEdk2

VsEdk2 is a simple x64 UEFI SDK for Visual Studio 2026 using LLVM's `clang-cl` compiler and `lld-link` linker. It includes EDK II headers and prebuilt libraries with UEFI-compatible stack cookie checks and stack probing.

## Set up Visual Studio 2026

1. Clone the VsEdk2 repository into your project.
2. Select `VsEdk2.props` through **Property Manager → Add Existing Property Sheet**.
3. Set **Configuration Type** to **Application (.exe)** and **Platform Toolset** to **LLVM (clang-cl)**.
4. Choose your module type under **Project Properties → VsEdk2 → Module Type**.

## Supported modules

| Module Type | Entry Point |
|---|---|
| UEFI Application (default) | `UefiMain` |
| DXE Driver | `UefiMain` |
| DXE Runtime Driver | `UefiMain` |
| SMM Driver | `UefiMain` |
| Standalone MM Driver | `MmMain` |

## Build a UEFI application

```cpp
#include <VsEdk2.h>

EFI_STATUS EFIAPI UefiMain(
   EFI_HANDLE ImageHandle,
   EFI_SYSTEM_TABLE* SystemTable
)
{
   Print(L"Hello from VsEdk2!\r\n");

   return EFI_SUCCESS;
}
```

## Build a driver

DXE and SMM drivers use the same entry point as UEFI applications.

Standalone MM drivers use the following entry point.

```cpp
#include <VsEdk2.h>

EFI_STATUS EFIAPI MmMain(
   EFI_HANDLE ImageHandle,
   EFI_MM_SYSTEM_TABLE* MmSystemTable
)
{
   return EFI_SUCCESS;
}
```

Driver builds automatically generate `.efi` and `.ffs` files. The file GUID and required protocols can be configured under **Project Properties → VsEdk2**.

## C++ support

VsEdk2 uses `/std:c++latest` with RTTI enabled and exceptions disabled. It supports `new`, `delete`, smart pointers, strings, vectors, views, `std::format` and `std::chrono`.

### Clocks and time zones

- `steady_clock` detects the invariant TSC rate at startup. If detection is unavailable, supply the platform's constant rate in Hz with `VsEdk2SetTscFrequency` before first use.
- `system_clock` uses firmware time and assumes UTC when the offset is unspecified. SMM and standalone MM require a `VsEdk2SetTimeSource` callback.
- `current_zone()` defaults to UTC. Use `VsEdk2SetTimeZone("Europe/Amsterdam")` to select a zone.

Unavailable clocks and operations that would throw invoke the SDK failure handler and trap. DXE runtime drivers must release pool-backed objects before `ExitBootServices()`, including the time-zone cache with `VsEdk2ReleaseTimeZones()` if used.

## Licenses

See the [license files](Licenses/).
