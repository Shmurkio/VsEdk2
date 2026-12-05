# VsEdk2

VsEdk2 is a simple x64 UEFI SDK for Visual Studio 2026 and MSVC v145.
It includes EDK2 headers and a prebuilt `VsEdk2.lib` with the corresponding code
and a UEFI-compatible stack-check implementation.

## Add VsEdk2 To a Project

1. Clone VsEdk2 repository into your project
2. Select `VsEdk2.props` in Visual Studio: Property Manager -> Add Existing Property Sheet
3. Include `<VsEdk2.h>` and call `ProcessLibraryConstructorList` once with the firmware provided ImageHandle and SystemTable

## Licenses
See the [license files](Licenses/)