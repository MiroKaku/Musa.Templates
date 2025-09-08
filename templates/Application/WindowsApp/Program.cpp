#include "PrecompiledHeader.h"
#include "MainWindow.h"

namespace MusaSamplesWinApp
{
    extern"C" int WINAPI wWinMain(HINSTANCE Instance, HINSTANCE PrevInstance, PWSTR CmdLine, int CmdShow)
    {
        UNREFERENCED_PARAMETER(Instance);
        UNREFERENCED_PARAMETER(PrevInstance);
        UNREFERENCED_PARAMETER(CmdLine);
        UNREFERENCED_PARAMETER(CmdShow);

        // Initialize WinRt Instance
        winrt::init_apartment();

        // Main windows is inherited from the Main Window class, which is an extension of the DesktopWindow Class.
        // Here we initialize the main window and set the title
        auto window = MainWindow(L"Hello, MusaSamplesWinApp!");

        return window.Run();
    }

}
