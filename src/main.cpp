#include "vulkan/vulkan_core.h"
#include <cstdint>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
//#include <stdexcept>
#include <cstdlib>

class Vulkanapp {
    public:
        void run(){
            initwindow();
            mainloop();
            cleanup();
            createinstance();
            pickPhysicalDevice();
        }
    private:
        GLFWwindow* window;
        void initwindow(){
            glfwInit();
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            window = glfwCreateWindow(800, 600, "Vulkan", nullptr, nullptr);

        }
        void mainloop(){
            while (!glfwWindowShouldClose(window)) {
                    glfwPollEvents();
            }
        }

        VkInstance instance = VK_NULL_HANDLE;
        void createinstance(){
            VkApplicationInfo appinfo{};
            appinfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
            appinfo.pApplicationName = "Testing";
            appinfo.applicationVersion = VK_MAKE_VERSION(1,0,0);
            appinfo.pEngineName = "NoEngine";
            appinfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
            appinfo.applicationVersion = VK_MAKE_API_VERSION(0,1,3,0);
            VkInstanceCreateInfo createinfo{};
            createinfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
            createinfo.pApplicationInfo = &appinfo;
            uint32_t glfwExtensionCount = 0;
            const char** glfwExtensions;
            glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
            createinfo.enabledExtensionCount = glfwExtensionCount;
            createinfo.ppEnabledExtensionNames = glfwExtensions;
            createinfo.enabledLayerCount = 0;
            const char* layers[] = { "VK_LAYER_KHRONOS_validation" };
            createinfo.enabledLayerCount = 1;
            createinfo.ppEnabledLayerNames = layers;

            uint32_t extensionCount = 0;
            vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
            std::vector<VkExtensionProperties> extensions(extensionCount);
            vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());
            for (const auto& extension : extensions) {
                std::cout << '\t' << extension.extensionName << '\n';
            }
            VkResult result = vkCreateInstance(&createinfo,nullptr,&instance);
        }
        bool isDeviceSuitable(VkPhysicalDevice device) {
            VkPhysicalDeviceProperties deviceProperties;
            vkGetPhysicalDeviceProperties(device, &deviceProperties);
            return true;
        }
        void pickPhysicalDevice(){
            VkPhysicalDevice phyDevice;
            uint32_t devicecount;
            vkEnumeratePhysicalDevices(instance, &devicecount, nullptr);
            if (devicecount == 0) {
                throw std::runtime_error("failed to find GPUs with Vulkan support!");
            }
            std::vector<VkPhysicalDevice> devices(devicecount);
            vkEnumeratePhysicalDevices(instance, &devicecount, devices.data());
            for (const auto& device : devices) {
                if (isDeviceSuitable(device)) {
                    phyDevice = device;
                    break;
                }
            }
            if (phyDevice == VK_NULL_HANDLE) {
                throw std::runtime_error("failed to find a suitable GPU!");
            }
        }


        void cleanup(){
            vkDestroyInstance(instance, nullptr);
            glfwDestroyWindow(window);
            glfwTerminate();
        }
};

int main(){
    Vulkanapp app;
    try {
            app.run();
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
            return EXIT_FAILURE;
        }

        return EXIT_SUCCESS;

}
