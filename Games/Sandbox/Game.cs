using System.Runtime.InteropServices;
using Engine;

namespace Sandbox;

public static class Game
{
    [UnmanagedCallersOnly] public static void Init()
    {
        Log.Info("Hello!");
    }    
}

