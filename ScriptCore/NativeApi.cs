using System.Runtime.InteropServices;

namespace Engine;

public enum LogLevel : int { Trace = 0, Debug = 1, Info = 2, Warn = 3, Error = 4, Critical = 5 }

[StructLayout(LayoutKind.Sequential)]
public unsafe struct NativeApi
{
    public delegate* unmanaged<LogLevel, byte*, void> Log;
}

public static unsafe class Native
{
    public static NativeApi* Api;
}