using System.Reflection;
using System.Runtime.InteropServices;
using System.Runtime.Loader;

namespace Engine.Internal;

internal static unsafe class Bootstrap
{
    private static Game? _game;

    [UnmanagedCallersOnly]
    internal static int Init(NativeApi* api, byte* gameAssemblyPath)
    {
        try
        {
            Native.Api = api;
        
            string path = Marshal.PtrToStringUTF8((nint)gameAssemblyPath)!;
        
            AssemblyLoadContext context = AssemblyLoadContext.GetLoadContext(typeof(Bootstrap).Assembly)!;
            Assembly assembly = context.LoadFromAssemblyPath(path);
        
            Type? type = assembly.GetTypes().FirstOrDefault(t => t.IsSubclassOf(typeof(Game)) && !t.IsAbstract);
            if (type == null)
            {
                Log.Critical("Couldn't find the game in assembly located at: " + path);
                return 1;
            }
        
            _game = (Game)Activator.CreateInstance(type)!;

        
            _game.Init();
        }
        catch (Exception e)
        {
            Log.Error(e.ToString());
            return 1;
        }
        
        return 0;
    }

    [UnmanagedCallersOnly]
    internal static void Update(float deltaTime)
    {
        if (_game == null)
        {
            Log.Error("s_Game is null. Call Init() first.");
            return;
        }
        
        try
        {
            _game.Update(deltaTime);
        }
        catch (Exception e)
        {
            Log.Error(e.ToString());
        }
    }
}