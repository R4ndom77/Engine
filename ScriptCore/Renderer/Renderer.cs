using Engine.Internal;

namespace Engine.Renderer;

public static unsafe class Renderer
{
    public static void DrawMesh(Mesh mesh)
    {
        Native.Api->DrawMesh(mesh.GetHandle());
    }
    
    internal static Handle CreateMesh(ReadOnlySpan<Vertex> vertices, ReadOnlySpan<uint> indices)
    {
        fixed (uint* i = indices)
        fixed (Vertex* v = vertices)
        {
            return Native.Api->CreateMesh(v, (uint)vertices.Length, i, (uint)indices.Length);            
        }
    }

    internal static void DestroyMesh(Handle mesh)
    {
        Native.Api->DestroyMesh(mesh);
    }
}