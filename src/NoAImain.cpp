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
        void DoesItTasteGood(const std::vector<VkPhysicalDevice> &PhysicalDevice){
            std::vector<VkPhysicalDeviceProperties2> props(PhysicalDevice.size(),{});
            for(size_t i = 0; i<PhysicalDevice.size(); i++){
                props[i].sType =VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
                vkGetPhysicalDeviceProperties2(PhysicalDevice[i], &props[i]);
                uint32_t version = props[i].properties.apiVersion;
                std::string msg = std::format(
                    "IndexNumber: {} - DeviceID: {} \n"
                    "|-DeviceName: {} \n"
                    "|-DriverVersion: {} \n"
                    "|-SupportedAPIversione: {}",
                    i,
                    props[i].properties.deviceID,
                    props[i].properties.deviceName,
                    props[i].properties.driverVersion,
                    std::format("{}.{}.{}", VK_API_VERSION_MAJOR(version), VK_API_VERSION_MINOR(version), VK_API_VERSION_PATCH(version))
                );
                std::cout << msg << std::endl;
                
            }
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
