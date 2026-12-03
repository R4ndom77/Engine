using System.Numerics;

namespace Engine.Renderer;

public struct Vertex
{
    public Vertex(Vector2 position, Vector3 color)
    {
        Position = position;
        Color = color;
    }
    
    public Vector2 Position;
    public Vector3 Color;
}