using System.Numerics;
using Engine;
using Engine.Renderer;

namespace Sandbox;

public class SandboxGame : Game
{
    private static readonly Vertex[] SquareVertices =
    [
        new(new Vector2(-0.5f, -0.5f), new Vector3(1.0f, 0.0f, 0.0f)),
        new(new Vector2( 0.5f, -0.5f), new Vector3(0.0f, 1.0f, 0.0f)),
        new(new Vector2( 0.5f,  0.5f), new Vector3(0.0f, 0.0f, 1.0f)),
        new(new Vector2(-0.5f,  0.5f), new Vector3(1.0f, 1.0f, 1.0f)),
    ];

    private static readonly Vertex[] TriangleVertices =
    [
        new(new Vector2( 0.0f, -0.5f), new Vector3(1.0f, 0.0f, 0.0f)),
        new(new Vector2( 0.5f,  0.5f), new Vector3(0.0f, 1.0f, 0.0f)),
        new(new Vector2(-0.5f,  0.5f), new Vector3(0.0f, 0.0f, 1.0f)),
    ];

    private static readonly uint[] SquareIndices = [0, 1, 2, 2, 3, 0];

    private static readonly uint[] TriangleIndices = [0, 1, 2];
    
    private Mesh? _square;
    private Mesh? _triangle;
    private int _count = 0;
    private bool _isSquare = true;
    
    public override void Init()
    {
        Log.Info("Hello!");
        
        _square = new Mesh(SquareVertices, SquareIndices);
        _triangle = new Mesh(TriangleVertices, TriangleIndices);
    }

    public override void Update(float deltaTime)
    {
        if (_square == null || _triangle == null)
        {
            Log.Error("Square or Triangle is null!");
            return;
        }
        
        if (_count == 10000)
        {
            _count = 0;
            _isSquare = !_isSquare;
        }
        _count++;

        Renderer.DrawMesh(_isSquare ? _square : _triangle);
    }
}
