using System.Runtime.InteropServices;

NativeMethods.DrawChange();
NativeMethods.entry();
partial class NativeMethods
{
    [LibraryImport("runtime")]
    public static partial void DrawChange();

    [LibraryImport("runtime")]
    public static partial void entry();
}


