using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static Driver_Injector.Injector.Inject;

namespace Driver_Injector.Injector
{
    public class ExecutionResultHandler
    {
        public static void HandleResult(ExecutionResult result)
        {
            switch (result)
            {
                case ExecutionResult.Success:
                    Console.WriteLine("[+] Success!");
                    break;
                case ExecutionResult.ProcessNotFound:
                    Console.WriteLine("[-] Process not found!");
                    break;
                case ExecutionResult.MemoryAllocationError:
                    Console.WriteLine("[-] Failed to allocate memory!");
                    break;
                case ExecutionResult.WriteMemoryError:
                    Console.WriteLine("[-] Failed to write memory!");
                    break;
                case ExecutionResult.ExecutionError:
                    Console.WriteLine("[-] Failed to execute!");
                    break;
                case ExecutionResult.UnknownError:
                    Console.WriteLine("[-] Unknown Error!");
                    break;
                default:
                    Console.WriteLine("[-] Error");
                    break;
            }
        }
    }
    public enum ExecutionResult
    {
        Success,
        Failed,
        ProcessNotFound,
        MemoryAllocationError,
        WriteMemoryError,
        ExecutionError,
        UnknownError
    }

}
