using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Driver_Injector.Net
{
    public class FileDownloader
    {
        private static readonly HttpClient client;

        static FileDownloader()
        {
            client = new HttpClient();
            client.DefaultRequestHeaders.Add("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/119.0.0.0 Safari/537.36"); // MUST BE!
        }

        public static async Task<byte[]> DownloadFileAsBytesAsync(string url)
        {
            byte[] fileBytes = await client.GetByteArrayAsync(url);
            return fileBytes;
        }
    }

}
