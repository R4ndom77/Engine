using System.Text;
using Engine.Internal;

namespace Engine;

public static unsafe class Log
{
    public static void Trace(string message) => Write(LogLevel.Trace, message);
    public static void Debug(string message) => Write(LogLevel.Debug, message);
    public static void Info(string message) => Write(LogLevel.Info, message);
    public static void Warn(string message) => Write(LogLevel.Warn, message);
    public static void Error(string message) => Write(LogLevel.Error, message);
    public static void Critical(string message) => Write(LogLevel.Critical, message);

    private static void Write(LogLevel level, string message)
    {
        if (Native.Api == null)
        {
            Console.Error.WriteLine("Using default C# logger. Native.Api not initialized.");
            Console.Error.WriteLine(message);
        }
        
        byte[] utf8 = Encoding.UTF8.GetBytes(message + '\0');
        fixed (byte* p = utf8)
        {
            Native.Api->Log(level, p);
        }
    }
}