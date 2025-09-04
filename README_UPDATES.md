# ClarionChat Updates

This document provides instructions for applying the latest updates to the ClarionChat DLL and database.

## Overview of Changes

The latest update includes the following changes:

1. **Provider References**: Changed from using GUIDs to using provider names directly
   - The `aiChatHeader` table now stores the provider name instead of the provider GUID
   - The `aiUsage` table now has a `ProviderName` column instead of `ProviderGUID`
   - Added a `getProviderByName` method to the `DatabaseManager` class

2. **Message Processing**: Added a `Processed` flag to chat messages
   - Added a `processed` field to the `ChatDetail` structure
   - Added a `Processed` column to the `aiChatDetail` table
   - Modified the `SendChatMessage` function to mark messages as processed

3. **Position Tracking**: Added a `LastPosition` field to chat headers
   - Added a `lastPosition` field to the `ChatHeader` structure
   - Added a `LastPosition` column to the `aiChatHeader` table
   - Modified the `SendChatMessage` function to use the `LastPosition` field

4. **Build Process**: Ensured the DLL is built as 32-bit for Clarion compatibility

## Applying Database Schema Changes

To apply the database schema changes, follow these steps:

1. Make a backup of your existing database
2. Open a command prompt
3. Navigate to the directory containing the `update_schema_full.sql` file
4. Run the following command:

```bash
sqlite3 path/to/clarionai.sqlite < update_schema_full.sql
```

Replace `path/to/clarionai.sqlite` with the actual path to your database file.

## Building the DLL

To build the ClarionChat DLL, follow these steps:

1. Open a PowerShell terminal
2. Navigate to the project directory
3. Create a build directory and run CMake:

```powershell
cd h:/Dev/AIProjects/ClarionChat
if (Test-Path -Path "build") { Remove-Item -Recurse -Force build }
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A Win32 ..
cmake --build . --config Release
```

## Verifying the DLL

To verify that the DLL is built as 32-bit (required for Clarion compatibility), you can use the following PowerShell script:

```powershell
$dllPath = "H:/Dev/AIProjects/ClarionChat/build/bin/Release/ClarionChat.dll"
if (Test-Path $dllPath) {
    $bytes = [System.IO.File]::ReadAllBytes($dllPath)
    $peOffset = [BitConverter]::ToInt32($bytes, 0x3C)
    $machineType = [BitConverter]::ToUInt16($bytes, $peOffset + 4)
    if ($machineType -eq 0x014c) {
        "32-bit DLL (x86)"
    } elseif ($machineType -eq 0x8664) {
        "64-bit DLL (x64)"
    } else {
        "Unknown architecture: $machineType"
    }
} else {
    "DLL not found at $dllPath"
}
```

## Testing the Changes

To test the changes, you can use the `TestProcessedFlag.exe` executable:

```powershell
cd h:/Dev/AIProjects/ClarionChat/build/bin/Release
./TestProcessedFlag.exe
```

This will test both the Processed flag and the LastPosition field by:
- Checking the current LastPosition in the header
- Adding a new chat detail with processed=0
- Calling SendChatMessage
- Verifying that the LastPosition was updated correctly
- Verifying that the chat detail was marked as processed

## Troubleshooting

If you encounter any issues, check the following:

1. Make sure the database schema changes were applied correctly
2. Verify that the DLL is built as 32-bit
3. Check the log output for any error messages
4. Ensure that the DLL is properly registered with Clarion

## Future Enhancements

For information about future enhancements, please refer to the following Architecture Decision Records (ADRs):

- ADR 008: Provider Name References and Build Process
- ADR 009: Database Schema Enhancements
- ADR 010: Future Enhancements and Optimizations

These ADRs provide detailed information about the changes made and planned for the future.