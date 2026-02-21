#define UNICODE 1
#include <windows.h>
#include "version.h"
#include "detours.h"
#include <string>

struct WinRTRect {
    float x, y, width, height;
};

typedef HRESULT(__stdcall* GetBounds_t)(void* instance, WinRTRect* rect);

GetBounds_t TrueGetBounds = nullptr;

HRESULT static __stdcall HookedGetBounds(void* instance, WinRTRect* rect) {
    HRESULT hr = TrueGetBounds(instance, rect);

    if (hr == S_OK && rect != nullptr) {
        float ratio = rect->width / rect->height;

        if (ratio >= 1.74f && ratio <= 1.80f) {

            rect->height = rect->width / 1.80f;
        }
    }
    return hr;
}

static void InstallHook() {
    // Dynamically find the base address of Windows.UI.dll
    HMODULE hUI = GetModuleHandleA("Windows.UI.dll");
    if (!hUI) return;

    // Apply your calculated offset: 0x49530
    TrueGetBounds = (GetBounds_t)((BYTE*)hUI + 0x49530);

    // Start Detours transaction
    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());
    DetourAttach(&(PVOID&)TrueGetBounds, HookedGetBounds);

    if (DetourTransactionCommit() == NO_ERROR) {
        OutputDebugStringA("RatioFix: Hook successfully applied to Windows.UI.dll!");
    }
}

static BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Load, hModule, NULL, NULL);
        LONG Error;
        DetourRestoreAfterWith();
        DetourTransactionBegin();
        DetourUpdateThread(GetCurrentThread());
        InstallHook();
        Error = DetourTransactionCommit();

        if (Error == NO_ERROR)
            OutputDebugString(TEXT("Hooked Success"));
        else
            OutputDebugString(TEXT("Hook Error"));

        break;
    case DLL_PROCESS_DETACH:
        FreeLibrary(version_dll); 
        DetourTransactionBegin();
        DetourUpdateThread(GetCurrentThread()); 
        DetourDetach(&(PVOID&)TrueGetBounds, HookedGetBounds);
        Error = DetourTransactionCommit();

        if (Error == NO_ERROR)
            OutputDebugString(TEXT("Un-Hooked Success"));
        else
            OutputDebugString(TEXT("Un-Hook Error"));
        break;
    }
    return TRUE;
}
