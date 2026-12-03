using System.Runtime.InteropServices;
using Engine.Renderer;

namespace Engine.Internal;

internal enum LogLevel : int { Trace = 0, Debug = 1, Info = 2, Warn = 3, Error = 4, Critical = 5 }

[StructLayout(LayoutKind.Sequential)]
internal struct Handle
{
    internal uint Index;
    internal uint Generation;
}

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct NativeApi
{
    internal delegate* unmanaged<LogLevel, byte*, void> Log;
    internal delegate* unmanaged<Vertex*, uint, uint*, uint, Handle> CreateMesh;
    internal delegate* unmanaged<Handle, void> DestroyMesh;
    internal delegate* unmanaged<Handle, void> DrawMesh;
}

internal static unsafe class Native
{
    internal static NativeApi* Api;
}