# VsEdk2

Build x64 UEFI applications and drivers in Visual Studio 2026 with EDK II and C++. The SDK uses `/std:c++latest` with RTTI enabled and exceptions disabled.

## Build a UEFI application

1. Clone or extract VsEdk2 into your project directory.
2. In an empty x64 C++ project, set **Configuration Type** to **Application (.exe)** and **Platform Toolset** to **LLVM (clang-cl)**.
3. In **Property Manager**, add `VsEdk2.props` as an existing property sheet for Debug and Release.
4. Save this as `Main.cpp` and build to produce an `.efi` image.

```cpp
#include <VsEdk2.h>

EFI_STATUS EFIAPI UefiMain(EFI_HANDLE, EFI_SYSTEM_TABLE*)
{
    Print(L"Hello from VsEdk2!\r\n");
    return EFI_SUCCESS;
}
```

## Drivers and FFS packaging

Under **Project Properties → VsEdk2**, select **Module Type**. DXE, DXE runtime and SMM drivers use `UefiMain`. Standalone MM drivers use `MmMain`.

Drivers also produce an `.ffs` file by default when a file GUID is available. To package an application, set **Generate FFS** to **Yes**. Each file needs a unique GUID, which defaults to the project GUID.

[Licenses](Licenses/)
