#include <iostream>

#include <GLFW/glfw3.h>
#include <bgfx/bgfx.h>
#include <bgfx/platform.h>

#if defined(_WIN32)
#define GLFW_EXPOSE_NATIVE_WIN32
#elif defined(__linux__)
#define GLFW_EXPOSE_NATIVE_X11
#endif

#include <GLFW/glfw3native.h>

int main()
{
    // 1️⃣ Initialisation GLFW
    glfwInit();
    GLFWwindow *window = glfwCreateWindow(1280, 720, "3D Rendering", nullptr, nullptr);

    // 2️⃣ Récupération du handle natif pour bgfx
    bgfx::PlatformData plateform_data{};
#if defined(_WIN32)
    plateform_data.nwh = glfwGetWin32Window(window);
#elif defined(__linux__)
    plateform_data.nwh = (void *)(uintptr_t)glfwGetX11Window(window);
    plateform_data.ndt = glfwGetX11Display();
#endif

    std::cout << "Window created" << std::endl;

    // 3️⃣ Initialisation bgfx (Vulkan moderne)
    bgfx::Init init{};
    init.type = bgfx::RendererType::Vulkan;
    init.platformData = plateform_data;
    init.resolution.width = 1280;
    init.resolution.height = 720;
    init.resolution.reset = BGFX_RESET_VSYNC;
    std::cout << "VSYNC initialized" << std::endl;

    if (!bgfx::init(init))
    {
        std::cout << "Error while initiating bgfx, exiting..." << std::endl;
        return EXIT_FAILURE;
    }

    // 4️⃣ Boucle principale
    std::cout << "Entering main loop..." << std::endl;
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        bgfx::touch(0);
        bgfx::frame();
    }

    while (true)
    {
    }
    // 5️⃣ Cleanup
    bgfx::shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();

    return EXIT_SUCCESS;
}