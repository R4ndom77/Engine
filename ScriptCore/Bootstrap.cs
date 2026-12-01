using System.Reflection;
using System.Runtime.InteropServices;
using System.Runtime.Loader;

namespace Engine;

public static unsafe class Bootstrap
{
    private static Game? s_Game;

    [UnmanagedCallersOnly]
    public static int Init(NativeApi* api, byte* gameAssemblyPath)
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
        
            s_Game = (Game)Activator.CreateInstance(type)!;

        
            s_Game.Init();
        }
        catch (Exception e)
        {
            Log.Error(e.ToString());
            return 1;
        }
        
        return 0;
    }

    [UnmanagedCallersOnly]
    public static void Update(float deltaTime)
    {
        if (s_Game == null)
        {
            Log.Error("s_Game is null. Call Init() first.");
            return;
        }
        
        try
        {
            s_Game.Update(deltaTime);
        }
        catch (Exception e)
        {
            Log.Error(e.ToString());
        }
    }
}