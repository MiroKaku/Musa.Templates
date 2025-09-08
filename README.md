# Musa Templates

The repository contains a set of opinionated [dotnet new templates](https://learn.microsoft.com/dotnet/core/tools/custom-templates). I am happy to receive critique/feedback on the existing templates, so feel free to open issues.

It is an MSVC project templates based on [Mile.Project.Configurations](https://github.com/ProjectMile/Mile.Project.Configurations).

## Installing
Use [dotnet new install](https://learn.microsoft.com/dotnet/core/tools/dotnet-new-install) to install the templates.

```cli
dotnet new install Musa.Templates
```

## Updating
If you have previously installed the templates and want to install the latest version, you can use [dotnet new update](https://learn.microsoft.com/dotnet/core/tools/dotnet-new-update) to update your installed templates.
```cli
dotnet new update
```

## Uninstalling
```cli
dotnet new uninstall Musa.Templates
```

## Included Templates 
- [Solution](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Solution/Solution/README.md)
- [ConsoleApp](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Application/ConsoleApp/README.md)
- [WindowsApp](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Application/WindowsApp/README.md)
- [DynamicLibrary](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Library/DynamicLibrary/README.md)
- [StaticLibrary](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Library/StaticLibrary/README.md)
- [StaticLibraryForDriver](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Library/StaticLibraryForDriver/README.md)
- [WDMDriver](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Driver/WDMDriver/README.md)
- [KMDFDriver](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Driver/KMDFDriver/README.md)
- [UMDFDriver](https://github.com/MiroKaku/Musa.Templates/blob/main/templates/Driver/UMDFDriver/README.md)

## Examples
```cli
> dotnet new musa.sln --name TestSolution
> cd .\TestSolution
> dotnet new musa.console --name TestConsoleApp
```