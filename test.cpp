#include <windows.h>
#include <iostream>

// ============================================================================
// 1. DEFINE SDL3 FUNCTION SIGNATURES AND CONSTANTS
// ============================================================================
// We don't include <SDL3/SDL.h>, so we must define the structures and types ourselves.
struct SDL_Window;
struct SDL_Renderer;

// SDL3 Event structures are large, but we only need the 'type' field to check for quit.
struct SDL_Event {
    unsigned int type;
    unsigned char padding[124]; // Basic padding to safely hold SDL3 event variants
};

#define SDL_INIT_VIDEO 0x00000020U
#define SDL_EVENT_QUIT 0x100U // SDL3 Quit event ID

// Define function pointer types matching the SDL3 ABI
typedef bool (*SDL_Init_t)(unsigned int flags);
typedef bool (*SDL_CreateWindowAndRenderer_t)(const char* title, int width, int height, unsigned int flags, SDL_Window** window, SDL_Renderer** renderer);
typedef bool (*SDL_PollEvent_t)(SDL_Event* event);
typedef bool (*SDL_SetRenderDrawColor_t)(SDL_Renderer* renderer, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
typedef bool (*SDL_RenderClear_t)(SDL_Renderer* renderer);
typedef bool (*SDL_RenderPresent_t)(SDL_Renderer* renderer);
typedef void (*SDL_DestroyRenderer_t)(SDL_Renderer* renderer);
typedef void (*SDL_DestroyWindow_t)(SDL_Window* window);
typedef void (*SDL_Quit_t)(void);
typedef const char* (*SDL_GetError_t)(void);

int main() {
    // ============================================================================
    // 2. LOAD THE LOCAL DLL FILE
    // ============================================================================
    // ".\\SDL3.dll" explicitly forces Windows to look in the exact local directory
    // where your compiled .exe file lives.
    HMODULE hSDL = LoadLibraryA(".\\SDL3.dll");
    if (!hSDL) {
        std::cerr << "CRITICAL ERROR: Could not find or load local 'SDL3.dll'!\n";
        std::cerr << "Make sure SDL3.dll is sitting right next to this executable.\n";
        system("pause");
        return -1;
    }

    // ============================================================================
    // 3. MAP THE FUNCTIONS FROM THE DLL
    // ============================================================================
    auto _SDL_Init = (SDL_Init_t)GetProcAddress(hSDL, "SDL_Init");
    auto _SDL_CreateWindowAndRenderer = (SDL_CreateWindowAndRenderer_t)GetProcAddress(hSDL, "SDL_CreateWindowAndRenderer");
    auto _SDL_PollEvent = (SDL_PollEvent_t)GetProcAddress(hSDL, "SDL_PollEvent");
    auto _SDL_SetRenderDrawColor = (SDL_SetRenderDrawColor_t)GetProcAddress(hSDL, "SDL_SetRenderDrawColor");
    auto _SDL_RenderClear = (SDL_RenderClear_t)GetProcAddress(hSDL, "SDL_RenderClear");
    auto _SDL_RenderPresent = (SDL_RenderPresent_t)GetProcAddress(hSDL, "SDL_RenderPresent");
    auto _SDL_DestroyRenderer = (SDL_DestroyRenderer_t)GetProcAddress(hSDL, "SDL_DestroyRenderer");
    auto _SDL_DestroyWindow = (SDL_DestroyWindow_t)GetProcAddress(hSDL, "SDL_DestroyWindow");
    auto _SDL_Quit = (SDL_Quit_t)GetProcAddress(hSDL, "SDL_Quit");
    auto _SDL_GetError = (SDL_GetError_t)GetProcAddress(hSDL, "SDL_GetError");

    // ============================================================================
    // 4. RUN THE APPLICATION
    // ============================================================================
    if (!_SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: " << _SDL_GetError() << "\n";
        FreeLibrary(hSDL);
        return -1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!_SDL_CreateWindowAndRenderer("Local SDL3 DLL Example", 800, 600, 0, &window, &renderer)) {
        std::cerr << "Window/Renderer creation failed: " << _SDL_GetError() << "\n";
        _SDL_Quit();
        FreeLibrary(hSDL);
        return -1;
    }

    bool keep_running = true;
    SDL_Event event;

    // Main App Loop
    while (keep_running) {
        while (_SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                keep_running = false;
            }
        }

        // Draw a nice dark purple background
        _SDL_SetRenderDrawColor(renderer, 45, 20, 70, 255);
        _SDL_RenderClear(renderer);
        _SDL_RenderPresent(renderer);

        Sleep(16); // Primitive frame limiter (~60 FPS) to prevent 100% CPU usage
    }

    // ============================================================================
    // 5. CLEAN UP RESOURCES
    // ============================================================================
    _SDL_DestroyRenderer(renderer);
    _SDL_DestroyWindow(window);
    _SDL_Quit();
    FreeLibrary(hSDL); // Unloads the DLL from memory safely

    return 0;
}
