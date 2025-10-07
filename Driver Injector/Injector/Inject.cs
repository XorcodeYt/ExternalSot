using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using Driver_Injector.Driver;
using System.Net.Http;
using System.Threading.Tasks;
using Driver_Injector.Net;

namespace Driver_Injector.Injector
{
    public class Inject
    {
        string driverName = @"\\.\\{SotDriver3}";
        public void ExecuteShellcode(string processName, byte[] shellcode, byte[] dll)
        {

            uint processId = 0;

            while (processId == 0)
            {
                processId = Driver_Injector.Driver.Driver.GetProcessIdByName(processName); // Get PID 
                if (processId == 0)
                {
                    Console.WriteLine("[!] Waiting for process: " + processName);
                    Thread.Sleep(1000); 
                }
            }

            Console.WriteLine("[+] Target Pid = " + processId);


            Driver_Injector.Driver.Driver driver = new Driver_Injector.Driver.Driver(driverName, processId); // Create Driver


            ulong allocatedMemoryAddress = driver.AllocateMemory(shellcode.Length, 0x1000, 0x40);   // Allocate Memory
            if (allocatedMemoryAddress == 0)
            {
                ExecutionResultHandler.HandleResult(ExecutionResult.MemoryAllocationError);
                return;
            }
            Console.WriteLine("[+] Allocated Memory Address = 0x" + allocatedMemoryAddress.ToString("X")); 


            ulong kernel32Base = driver.GetModuleBase("kernel32.dll"); // Get base from kernel32.dll
            if (kernel32Base == 0)
            {
                ExecutionResultHandler.HandleResult(ExecutionResult.ProcessNotFound);
                return;
            }
            Console.WriteLine("[+] kernel32.dll Base = 0x" + kernel32Base.ToString("X"));

            IntPtr kernel32Handle = Driver_Injector.Driver.Driver.GetModuleHandle("kernel32.dll");
            IntPtr winExecAddr = Driver_Injector.Driver.Driver.GetProcAddress(kernel32Handle, "WinExec");
            IntPtr exitThreadAddr = Driver_Injector.Driver.Driver.GetProcAddress(kernel32Handle, "ExitThread");

            Console.WriteLine("[+] WinExec Address = 0x"  + winExecAddr.ToString("X"));
            Console.WriteLine("[+] ExitThread Address = 0x" + exitThreadAddr.ToString("X"));


            ulong gameBase = driver.GetModuleBase(processName); // Get base from Game
            if (gameBase == 0)
            {
                ExecutionResultHandler.HandleResult(ExecutionResult.ProcessNotFound);
                return;
            }
            Console.WriteLine("[+] Game Base = 0x" + gameBase.ToString("X"));

            ulong hookAddress = gameBase + 0x96C8EBE;

            //Array.Copy(shellcode, 0 /* change to real */ , 0x0 /*change to real */, dll);

            bool writeResult = driver.WriteShellcodeData(allocatedMemoryAddress, shellcode); // Write Shellcode
            if (!writeResult)
            {
                ExecutionResultHandler.HandleResult(ExecutionResult.WriteMemoryError);
                return;
            }
            Console.WriteLine("[+] Shellcode written successfully");

            long relOffset = (long)allocatedMemoryAddress - ((long)hookAddress + 5);

            byte[] patch = new byte[5];
            patch[0] = 0xE9; // jmp opcode
            BitConverter.GetBytes((int)relOffset).CopyTo(patch, 1);

            bool hookWriteResult = driver.WriteShellcodeData(hookAddress, patch); // Hook Init() with Shellcode
            if (!hookWriteResult)
            {
                ExecutionResultHandler.HandleResult(ExecutionResult.WriteMemoryError);
                return;
            }
            Console.WriteLine("[+] Hook applied successfully");


        }

    }

}
