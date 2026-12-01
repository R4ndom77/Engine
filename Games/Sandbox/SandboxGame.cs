using Engine;

namespace Sandbox;

public class SandboxGame : Game
{
    public override void Init()
    {
        Log.Info("Hello!");
    }

    public override void Update(float deltaTime)
    {
        Log.Trace("Update: " + deltaTime);
    }
}

