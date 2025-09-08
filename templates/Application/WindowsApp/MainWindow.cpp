#include "PrecompiledHeader.h"
#include "MainWindow.h"

namespace winrt
{
    using namespace Windows::UI::Composition;
    using namespace Windows::UI::Composition::Desktop;
    using namespace Windows::Foundation::Numerics;
}

MainWindow::~MainWindow() noexcept
{
    auto instance = winrt::check_pointer(GetModuleHandleW(nullptr));

    if (mWindow) {
        DestroyWindow(mWindow);
        mWindow = nullptr;
    }

    if (mWindowClass) {
        UnregisterClassW(reinterpret_cast<LPCWSTR>(mWindowClass), instance);
        mWindowClass = 0;
    }
}

MainWindow::MainWindow(LPCWSTR title) noexcept
{
    /* Dispatcher queue */
    mDispatcherQueueController = CreateDispatcherQueueController(
        DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE);

    mCompositor = winrt::Compositor();

    /* Window class */
    auto instance = winrt::check_pointer(GetModuleHandleW(nullptr));

    WNDCLASSEX wcex = { sizeof(wcex) };
    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.hInstance      = instance;
    wcex.hIcon          = LoadIconW(instance, IDI_APPLICATION);
    wcex.hIconSm        = LoadIconW(instance, IDI_APPLICATION);
    wcex.hCursor        = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground  = CreateSolidBrush(WINDOW_BACKGROUND);
    wcex.lpszClassName  = CLASS_NAME;
    winrt::check_bool(mWindowClass = RegisterClassExW(&wcex));

    /* Window */
    CreateWindowExW(
        WS_EX_COMPOSITED,
        CLASS_NAME, // declared in MicaWindow.h and defined above
        title,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        999, 666,
        HWND_DESKTOP,
        nullptr,
        instance,
        this
    );
    winrt::check_pointer(mWindow);

    ShowWindow(mWindow, SW_SHOWDEFAULT);
    UpdateWindow(mWindow);

    // The Mica controller needs to set a target with a root to recognize the visual base layer
    mTarget = CreateWindowTarget(mCompositor, mWindow);

    auto root = mCompositor.CreateContainerVisual();
    root.RelativeSizeAdjustment({ 1.0f, 1.0f });
    root.Offset({ 124, 12, 0 });
    mTarget.Root(root);

    srand((unsigned int)time(nullptr));
    for (int i = 0; i < 10; ++i) {
        double size = rand() % 150 + 50;
        double x = rand() % 600;
        double y = rand() % 200;
        AddElement((float)size, (float)x, (float)y);
    }
}

LRESULT MainWindow::MessageHandler(const UINT message, const WPARAM wparam, const LPARAM lparam) noexcept
{
    if (WM_DESTROY == message) {
        mTarget = nullptr;
    }

    return base_type::MessageHandler(message, wparam, lparam);
}

void MainWindow::AddElement(float size, float x, float y)
{
    if (mTarget.Root()) {
        auto visuals = mTarget.Root().as<winrt::ContainerVisual>().Children();
        auto visual = mCompositor.CreateSpriteVisual();

        auto    element = mCompositor.CreateSpriteVisual();
        uint8_t r = (uint8_t)(rand() % 255);
        uint8_t g = (uint8_t)(rand() % 255);
        uint8_t b = (uint8_t)(rand() % 255);

        element.Brush(mCompositor.CreateColorBrush({ 255, r, g, b }));
        element.Size({ size, size });
        element.Offset({ x, y, 0.0f, });

        auto animation = mCompositor.CreateVector3KeyFrameAnimation();
        auto bottom = (float)600 - element.Size().y;
        animation.InsertKeyFrame(1, { element.Offset().x, bottom, 0 });

        std::chrono::seconds duration(2);
        std::chrono::seconds delay(3);

        using timeSpan = std::chrono::duration<int, std::ratio<1, 1>>;
        animation.Duration(timeSpan(duration));
        animation.DelayTime(timeSpan(delay));
        element.StartAnimation(L"Offset", animation);
        visuals.InsertAtTop(element);

        visuals.InsertAtTop(visual);
    }
}
