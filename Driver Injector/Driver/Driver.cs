using System;
using System.Diagnostics;
using System.Runtime.InteropServices;


namespace Driver_Injector.Driver
{
    public class Driver
    {
        private IntPtr driverHandle;
        private readonly uint targetPid;

        public Driver(string driverName, uint targetPid)
        {
            this.driverHandle = CreateFile(driverName, 0xC0000000, 3, IntPtr.Zero, 3, 0, IntPtr.Zero); // GENERIC_READ | WRITE
            this.targetPid = targetPid;
        }

        public void Close() => CloseHandle(driverHandle);

        public ulong GetModuleBase(string moduleName)
        {
            var request = new Communication.KGetBaseModuleRequest
            {
                Pid = targetPid,
                Handle = 0,
                Name = moduleName
            };

            int size = Marshal.SizeOf(request);
            IntPtr ptr = Marshal.AllocHGlobal(size);
            Marshal.StructureToPtr(request, ptr, false);

            DeviceIoControl(driverHandle, Communication.IOCTL_GetModuleBase, ptr, size, ptr, size, out _, IntPtr.Zero);
            request = Marshal.PtrToStructure<Communication.KGetBaseModuleRequest>(ptr);
            Marshal.FreeHGlobal(ptr);
            return request.Handle;
        }

        public ulong AllocateMemory(int size, int allocationType, int protectType)
        {
            var request = new Communication.KAllocMemRequest
            {
                Pid = targetPid,
                Addr = 0,
                Size = (UIntPtr)size,
                AllocationType = (uint)allocationType,
                Protect = (uint)protectType
            };

            int structSize = Marshal.SizeOf(request);
            IntPtr ptr = Marshal.AllocHGlobal(structSize);
            Marshal.StructureToPtr(request, ptr, false);

            DeviceIoControl(driverHandle, Communication.IOCTL_AllocateMemory, ptr, structSize, ptr, structSize, out _, IntPtr.Zero);
            request = Marshal.PtrToStructure<Communication.KAllocMemRequest>(ptr);
            Marshal.FreeHGlobal(ptr);
            return request.Addr;
        }

        public bool WriteMemory(ulong destination, ulong source, int size)
        {
            var request = new Communication.KRwRequest
            {
                Pid = targetPid,
                Dst = destination,
                Src = source,
                Size = (ulong)size
            };

            int structSize = Marshal.SizeOf(request);
            IntPtr ptr = Marshal.AllocHGlobal(structSize);
            Marshal.StructureToPtr(request, ptr, false);

            bool result = DeviceIoControl(driverHandle, Communication.IOCTL_WriteMemory, ptr, structSize, IntPtr.Zero, 0, out _, IntPtr.Zero);
            Marshal.FreeHGlobal(ptr);
            return result;
        }

        public bool ReadMemory(ulong source, ulong destination, int size)
        {
            var request = new Communication.KRwRequest
            {
                Pid = targetPid,
                Dst = destination,
                Src = source,
                Size = (ulong)size
            };

            int structSize = Marshal.SizeOf(request);
            IntPtr ptr = Marshal.AllocHGlobal(structSize);
            Marshal.StructureToPtr(request, ptr, false);

            bool result = DeviceIoControl(driverHandle, Communication.IOCTL_ReadMemory, ptr, structSize, IntPtr.Zero, 0, out _, IntPtr.Zero);
            Marshal.FreeHGlobal(ptr);
            return result;
        }

        public bool ProtectMemory(ulong address, int size, int protectType)
        {
            var request = new Communication.KProtectMemRequest
            {
                Pid = targetPid,
                Addr = address,
                Size = (UIntPtr)size,
                Protect = (uint)protectType
            };

            int structSize = Marshal.SizeOf(request);
            IntPtr ptr = Marshal.AllocHGlobal(structSize);
            Marshal.StructureToPtr(request, ptr, false);

            bool result = DeviceIoControl(driverHandle, Communication.IOCTL_ProtectMemory, ptr, structSize, ptr, structSize, out _, IntPtr.Zero);
            Marshal.FreeHGlobal(ptr);
            return result;
        }

        public static uint GetProcessIdByName(string processName)
        {
            IntPtr snapshot = CreateToolhelp32Snapshot(0x00000002, 0); // TH32CS_SNAPPROCESS
            if (snapshot == IntPtr.Zero || snapshot == new IntPtr(-1))
                return 0;

            PROCESSENTRY32W entry = new PROCESSENTRY32W();
            entry.dwSize = (uint)Marshal.SizeOf(typeof(PROCESSENTRY32W));

            if (Process32FirstW(snapshot, ref entry))
            {
                do
                {
                    if (string.Equals(entry.szExeFile, processName, StringComparison.OrdinalIgnoreCase))
                    {
                        CloseHandle(snapshot);
                        return entry.th32ProcessID;
                    }
                } while (Process32NextW(snapshot, ref entry));
            }

            CloseHandle(snapshot);
            return 0;
        }

        public bool WriteShellcodeData(ulong destination, byte[] shellcode)
        {
            if (shellcode == null || shellcode.Length == 0)
                return false;

            IntPtr shellcodeBuffer = Marshal.AllocHGlobal(shellcode.Length);
            Marshal.Copy(shellcode, 0, shellcodeBuffer, shellcode.Length);

            var request = new Communication.KRwRequest
            {
                Pid = targetPid,
                Dst = destination,
                Src = (ulong)shellcodeBuffer,
                Size = (ulong)shellcode.Length
            };

            int structSize = Marshal.SizeOf(request);
            IntPtr requestPtr = Marshal.AllocHGlobal(structSize);
            Marshal.StructureToPtr(request, requestPtr, false);

            byte[] statusBuffer = new byte[4];
            GCHandle statusHandle = GCHandle.Alloc(statusBuffer, GCHandleType.Pinned);
            IntPtr statusPtr = statusHandle.AddrOfPinnedObject();

            bool result = DeviceIoControl(
                driverHandle,
                Communication.IOCTL_WriteShellcode,
                requestPtr,
                structSize,
                statusPtr,
                statusBuffer.Length,
                out int bytesReturned,
                IntPtr.Zero
            );

            int ntstatus = BitConverter.ToInt32(statusBuffer, 0);

            statusHandle.Free();
            Marshal.FreeHGlobal(shellcodeBuffer);
            Marshal.FreeHGlobal(requestPtr);

            return NT_SUCCESS(ntstatus);
        }

        public bool CreateRemoteThread(ulong startAddress)
        {
            var request = new Communication.KCreateThreadRequest
            {
                Pid = targetPid,
                StartAddress = startAddress
            };

            int structSize = Marshal.SizeOf(request);
            IntPtr ptr = Marshal.AllocHGlobal(structSize);
            Marshal.StructureToPtr(request, ptr, false);

            bool result = DeviceIoControl(driverHandle, Communication.IOCTL_CreateThread, ptr, structSize, IntPtr.Zero, 0, out _, IntPtr.Zero);
            Marshal.FreeHGlobal(ptr);
            return result;
        }

        private bool NT_SUCCESS(int status)
        {
            return status >= 0;
        }

        [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Unicode)]
        private static extern IntPtr CreateFile(string lpFileName, uint dwDesiredAccess,
            uint dwShareMode, IntPtr lpSecurityAttributes, uint dwCreationDisposition,
            uint dwFlagsAndAttributes, IntPtr hTemplateFile);

        [DllImport("kernel32.dll", SetLastError = true)]
        private static extern bool DeviceIoControl(IntPtr hDevice, uint dwIoControlCode,
            IntPtr lpInBuffer, int nInBufferSize,
            IntPtr lpOutBuffer, int nOutBufferSize,
            out int lpBytesReturned, IntPtr lpOverlapped);

        [DllImport("kernel32.dll")]
        private static extern bool CloseHandle(IntPtr hObject);

        [DllImport("kernel32.dll", SetLastError = true)]
        private static extern IntPtr CreateToolhelp32Snapshot(uint dwFlags, uint th32ProcessID);

        [DllImport("kernel32.dll", SetLastError = true)]
        private static extern bool Process32FirstW(IntPtr hSnapshot, ref PROCESSENTRY32W lppe);

        [DllImport("kernel32.dll", SetLastError = true)]
        private static extern bool Process32NextW(IntPtr hSnapshot, ref PROCESSENTRY32W lppe);

        [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
        public static extern IntPtr GetModuleHandle(string lpModuleName);

        [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Ansi)]
        public static extern IntPtr GetProcAddress(IntPtr hModule, string procName);

        [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
        private struct PROCESSENTRY32W
        {
            public uint dwSize;
            public uint cntUsage;
            public uint th32ProcessID;
            public IntPtr th32DefaultHeapID; 
            public uint th32ModuleID;
            public uint cntThreads;
            public uint th32ParentProcessID;
            public int pcPriClassBase;
            public uint dwFlags;

            [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 260)]
            public string szExeFile;
        }

    }
}
