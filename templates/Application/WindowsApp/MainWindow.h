#pragma once
#include "DesktopWindow.h"

class MainWindow : public DesktopWindow<MainWindow>
{
    static constexpr wchar_t  CLASS_NAME[] = L"MusaSamplesWinApp";
    static constexpr COLORREF WINDOW_BACKGROUND = RGB(0xFF, 0xFF, 0xFF); // #FFFFFF

    ATOM mWindowClass = 0;

    winrt::Windows::System::DispatcherQueueController             mDispatcherQueueController{ nullptr };
    winrt::Windows::UI::Composition::Compositor                   mCompositor{ nullptr };
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget mTarget{ nullptr };

public:
    ~MainWindow() noexcept;
    MainWindow(LPCWSTR title) noexcept;

    MainWindow(const MainWindow&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;
    MainWindow(MainWindow&&) = delete;
    MainWindow& operator=(MainWindow&&) = delete;

    HWND Window() const noexcept
    {
        return mWindow;
    }

    LRESULT MessageHandler(const UINT message, const WPARAM wparam, const LPARAM lparam) noexcept;

private:
    void AddElement(float size, float x, float y);
};
