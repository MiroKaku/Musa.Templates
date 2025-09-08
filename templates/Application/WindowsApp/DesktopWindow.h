// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
#pragma once

#include <Windows.UI.Composition.Interop.h>
#include <winrt/Windows.UI.Composition.Desktop.h>

#pragma comment(lib, "CoreMessaging.lib")

template <typename T>
class DesktopWindow
{
protected:
    HWND mWindow = nullptr;

public:
    using base_type = DesktopWindow;

    static T* GetThisFromHandle(const HWND window) noexcept
    {
        return reinterpret_cast<T*>(GetWindowLongPtr(window, GWLP_USERDATA));
    }

    static LRESULT CALLBACK WndProc(const HWND window, const UINT message, const WPARAM wparam, const LPARAM lparam) noexcept
    {
        WINRT_ASSERT(window);

        if (WM_NCCREATE == message) {
            auto cs = reinterpret_cast<CREATESTRUCT*>(lparam);
            T* that = static_cast<T*>(cs->lpCreateParams);
            WINRT_ASSERT(that);
            WINRT_ASSERT(!that->mWindow);
            that->mWindow = window;
            SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(that));
        } else if (T* that = GetThisFromHandle(window)) {
            return that->MessageHandler(message, wparam, lparam);
        }

        return DefWindowProcW(window, message, wparam, lparam);
    }

    LRESULT MessageHandler(const UINT message, const WPARAM wparam, const LPARAM lparam) noexcept
    {
        if (WM_DESTROY == message) {
            PostQuitMessage(0);
            return 0;
        }

        return DefWindowProcW(mWindow, message, wparam, lparam);
    }

    static int Run()
    {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        return static_cast<int>(msg.wParam);
    }

    static winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget CreateWindowTarget(
        const winrt::Windows::UI::Composition::Compositor& compositor,
        HWND window)
    {
        namespace abi = ABI::Windows::UI::Composition::Desktop;

        auto interop = compositor.as<abi::ICompositorDesktopInterop>();
        winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget target{ nullptr };
        winrt::check_hresult(interop->CreateDesktopWindowTarget(window, true,
            reinterpret_cast<abi::IDesktopWindowTarget**>(winrt::put_abi(target))));
        return target;
    }

    static winrt::Windows::System::DispatcherQueueController CreateDispatcherQueueController(
        _In_ DISPATCHERQUEUE_THREAD_TYPE            const ThreadMode,
        _In_ DISPATCHERQUEUE_THREAD_APARTMENTTYPE   const ComMode
    )
    {
        const DispatcherQueueOptions Options
        {
            sizeof(DispatcherQueueOptions),
            ThreadMode,
            ComMode
        };

        winrt::Windows::System::DispatcherQueueController Controller{ nullptr };
        winrt::check_hresult(::CreateDispatcherQueueController(Options,
            reinterpret_cast<ABI::Windows::System::IDispatcherQueueController**>(winrt::put_abi(Controller))));
        return Controller;
    }
};
