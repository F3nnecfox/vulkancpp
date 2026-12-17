#include "vulkan/vulkan_core.h"
#include <cstdint>
#define GLFW_INCLUDE_VULKAN
#include "GLFW/glfw3.h"
#include <stdexcept>
#include <vector>
#include <iostream>

class vulkanapp {
    public:
        uint16_t window_width;
        uint16_t window_height;
        const char *window_title;
        void run(){
            initwindow();
            initvulkan();
            mainloop();
            cleanup();
        }
    private:
        GLFWwindow *window;
        void initwindow(){
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            window = glfwCreateWindow(window_width, window_height, window_title, nullptr, nullptr);
        };
        VkInstance instance;
        void initvulkan(){
            createInstance();
            pickPhyDevice();
        };
        void mainloop(){
            while(!glfwWindowShouldClose(window)){
                glfwPollEvents();
            }
        };
        void cleanup(){
            //vk
            vkDestroyInstance(instance, nullptr);
            //GLFW
            glfwDestroyWindow(window);
            glfwTerminate();
        };
        void createInstance(){
            VkApplicationInfo appInfo{};
            appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
            appInfo.pApplicationName = window_title;
            appInfo.applicationVersion = VK_MAKE_API_VERSION(1, 0, 0, 0);
            appInfo.pEngineName = "Nothing";
            appInfo.engineVersion = VK_MAKE_API_VERSION(1, 0, 0, 0);
            appInfo.apiVersion = VK_API_VERSION_1_4;

            uint32_t glfwExtensionC = 0;
            const char **glfwExtension;
            VkInstanceCreateInfo instanceInfo{};
            instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
            instanceInfo.pApplicationInfo = &appInfo;
            instanceInfo.ppEnabledExtensionNames = glfwGetRequiredInstanceExtensions(&glfwExtensionC);
            instanceInfo.enabledExtensionCount = 0;

            if (vkCreateInstance(&instanceInfo, nullptr, &instance) != VK_SUCCESS) {
                throw std::runtime_error("failed to create instance!");
            }
        }
        bool DoesItTasteGood(VkPhysicalDevice PhysicalDevice){
            VkPhysicalDeviceProperties2 props;
            vkGetPhysicalDeviceProperties2(PhysicalDevice, &props);
            std::cout<<props.properties.deviceName<<std::endl;
            if(props.properties.apiVersion >= VK_API_VERSION_1_4)
            //12/18-0:30 fin here
            // good luck own future
        }
        void pickPhyDevice(){

            VkPhysicalDevice pPhysicalDevices = VK_NULL_HANDLE;
            uint32_t pPhysicalDeviceCount = 0;
            vkEnumeratePhysicalDevices(instance, &pPhysicalDeviceCount, &pPhysicalDevices);
            if(pPhysicalDeviceCount == 0){
                throw std::runtime_error("I cant see GPU ;(");
            }
            std::vector<VkPhysicalDevice>PhysicalDevices(pPhysicalDeviceCount);
            vkEnumeratePhysicalDevices(instance, &pPhysicalDeviceCount, PhysicalDevices.data());


        }

};
