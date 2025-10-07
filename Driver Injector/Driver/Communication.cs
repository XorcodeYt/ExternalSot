using System;
using System.Runtime.InteropServices;

namespace Driver_Injector.Driver
{
    public class Communication
    {
        // IOCTL Constants
        private const uint FILE_DEVICE_UNKNOWN = 0x00000022;
        private const uint METHOD_BUFFERED = 0;
        private const uint FILE_SPECIAL_ACCESS = 0;

        private static uint CTL_CODE(uint deviceType, uint function, uint method, uint access) =>
            (deviceType << 16) | (access << 14) | (function << 2) | method;

        public static readonly uint IOCTL_ReadMemory = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_SPECIAL_ACCESS); // Read Memory

        public static readonly uint IOCTL_WriteMemory = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x802, METHOD_BUFFERED, FILE_SPECIAL_ACCESS); // Write Memory

        public static readonly uint IOCTL_GetModuleBase = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x803, METHOD_BUFFERED, FILE_SPECIAL_ACCESS); // Get Base Adress

        public static readonly uint IOCTL_ProtectMemory = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x804, METHOD_BUFFERED, FILE_SPECIAL_ACCESS); // Protect Memory

        public static readonly uint IOCTL_AllocateMemory = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x805, METHOD_BUFFERED, FILE_SPECIAL_ACCESS); // Allocate Memory

        public static readonly uint IOCTL_WriteShellcode = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x806, METHOD_BUFFERED, FILE_SPECIAL_ACCESS); // Write Shellcode

        public static readonly uint IOCTL_CreateThread = CTL_CODE(FILE_DEVICE_UNKNOWN, 0x807, METHOD_BUFFERED, FILE_SPECIAL_ACCESS); // Create Theard

        // Structs
        [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
        public struct KGetBaseModuleRequest
        {
            public uint Pid;
            public ulong Handle;

            [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 260)]
            public string Name;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct KRwRequest
        {
            public uint Pid;
            public ulong Src;
            public ulong Dst;
            public ulong Size;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct KAllocMemRequest
        {
            public uint Pid;
            public uint AllocationType;
            public uint Protect;
            public ulong Addr;
            public ulong Size;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct KProtectMemRequest
        {
            public uint Pid;
            public uint Protect;
            public ulong Addr;
            public ulong Size;
        }

        [StructLayout(LayoutKind.Sequential)]
        public struct KCreateThreadRequest
        {
            public uint Pid;
            public ulong StartAddress;
        }
    }
}
