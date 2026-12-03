using Engine.Internal;

namespace Engine.Renderer;

public class Mesh
{
    public Mesh(ReadOnlySpan<Vertex> vertices, ReadOnlySpan<uint> indices)
    {
        _handle = Renderer.CreateMesh(vertices, indices);
    }

    ~Mesh()
    {
        Renderer.DestroyMesh(_handle);
    }
    
    private readonly Handle _handle;
    
    internal Handle GetHandle() { return _handle; }
}