# Runtime



## How to Build and Run

### startup
```.sh

cd ../share

./build.sh

cd ../runtime

cmake . -B "build/linux" -G "Ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build "build/linux"

dotnet new console -o app --aot

cd app

dotnet publish -c Debug && ./bin/Debug/net10.0/linux-x64/publish/app
```

add to

```.csproj
<Project Sdk="Microsoft.NET.Sdk">

    <PropertyGroup>
        <OutputType>Exe</OutputType>
        <TargetFramework>net10.0</TargetFramework>
        <ImplicitUsings>enable</ImplicitUsings>
        <Nullable>enable</Nullable>
        <PublishAot>true</PublishAot>
        <InvariantGlobalization>true</InvariantGlobalization>
         <AllowUnsafeBlocks>true</AllowUnsafeBlocks>
    </PropertyGroup>

    <ItemGroup>
        <None Include="../build/linux/libruntime.so" CopyToOutputDirectory="PreserveNewest" />
    </ItemGroup>

</Project>
```
