#include "vulkan/vulkan_core.h"
#include <cstdint>
#define GLFW_INCLUDE_VULKAN
#include "GLFW/glfw3.h"
#include <stdexcept>
#include <vector>
#include <iostream>
#include <format>
#include <string>
#include <set>
//#include <optional>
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
            glfwInit();
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            window = glfwCreateWindow(window_width, window_height, window_title, nullptr, nullptr);
        };

        void initvulkan(){
            createInstance();
            CreateWindowSurface();
            pickPhyDevice();
            createLogicalDevice();

        };
        void mainloop(){
            while(!glfwWindowShouldClose(window)){
                glfwPollEvents();
            }
        };
        void cleanup(){
            //vk
            vkDestroyDevice(DeviceTree[PrimaryDeviceIndex].LogicDevice, nullptr);
            vkDestroySurfaceKHR(instance, surface, nullptr);
            vkDestroyInstance(instance, nullptr);
            //GLFW
            glfwDestroyWindow(window);
            glfwTerminate();
        };
        VkInstance instance;

        struct QueueInfo{
            uint32_t QueueCount;
            bool Graphic;
            bool Compute;
            bool Transfer;
            bool Present;
        };
        struct SwapChainSupportDetails {
            VkSurfaceCapabilitiesKHR capabilities;
            std::vector<VkSurfaceFormatKHR> formats;
            std::vector<VkPresentModeKHR> presentModes;

        };
        struct DeviceInfoTree {
            VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE;
            VkPhysicalDeviceProperties2 DeviceProp;
            VkDevice LogicDevice;
            VkQueue Queue;
            std::vector<VkQueueFamilyProperties2> QueueFamilies;
            std::vector<QueueInfo> QueueFamiliesInfo;
            std::vector<VkExtensionProperties> ExtensionProps;
            SwapChainSupportDetails Details;
        };
        std::vector<DeviceInfoTree> DeviceTree;
        uint32_t PrimaryDeviceIndex;
        uint32_t PrimaryQueueIndex;
        VkSurfaceKHR surface;
        const std::vector<const char*> deviceExtensions = {
            VK_KHR_SWAPCHAIN_EXTENSION_NAME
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
            const char **glfwExtension = glfwGetRequiredInstanceExtensions(&glfwExtensionC);;
            VkInstanceCreateInfo instanceInfo{};
            instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
            instanceInfo.pApplicationInfo = &appInfo;
            instanceInfo.ppEnabledExtensionNames = glfwExtension;
            instanceInfo.enabledExtensionCount = glfwExtensionC;

            if (vkCreateInstance(&instanceInfo, nullptr, &instance) != VK_SUCCESS) {
                throw std::runtime_error("failed to create instance!");
            }
        }

        void pickPhyDevice(){
            uint32_t PhysicalDeviceCount = 0;
            vkEnumeratePhysicalDevices(instance, &PhysicalDeviceCount, nullptr);
            if(PhysicalDeviceCount == 0){throw std::runtime_error("I cant see GPU ;(");}
            std::vector<VkPhysicalDevice> handles(PhysicalDeviceCount);
            vkEnumeratePhysicalDevices(instance, &PhysicalDeviceCount, handles.data());
            DeviceTree.resize(PhysicalDeviceCount);
            for(uint32_t i = 0; i < PhysicalDeviceCount; i++)
                    DeviceTree[i].PhysicalDevice = handles[i];
            DoesItTasteGood();
        }

        void DoesItTasteGood(){
            for(size_t i = 0; i<DeviceTree.size(); i++){
                DeviceTree[i].DeviceProp.sType =VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
                vkGetPhysicalDeviceProperties2(DeviceTree[i].PhysicalDevice, &DeviceTree[i].DeviceProp);
                uint32_t version = DeviceTree[i].DeviceProp.properties.apiVersion;

                uint32_t QueueFamilyC;
                vkGetPhysicalDeviceQueueFamilyProperties2(DeviceTree[i].PhysicalDevice,&QueueFamilyC,nullptr);
                DeviceTree[i].QueueFamilies.resize(QueueFamilyC,{});
                DeviceTree[i].QueueFamiliesInfo.resize(QueueFamilyC,{});
                for (VkQueueFamilyProperties2 &p : DeviceTree[i].QueueFamilies) {
                    p.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
                    p.pNext = nullptr;
                }
                vkGetPhysicalDeviceQueueFamilyProperties2(DeviceTree[i].PhysicalDevice,&QueueFamilyC,DeviceTree[i].QueueFamilies.data());

                for(uint32_t j = 0; j < QueueFamilyC;j++){
                    DeviceTree[i].QueueFamiliesInfo[j].QueueCount = DeviceTree[i].QueueFamilies[j].queueFamilyProperties.queueCount;
                    VkQueueFlags flag = DeviceTree[i].QueueFamilies[j].queueFamilyProperties.queueFlags;
                    DeviceTree[i].QueueFamiliesInfo[j].Graphic = (flag & VK_QUEUE_GRAPHICS_BIT) != 0;
                    DeviceTree[i].QueueFamiliesInfo[j].Compute = (flag & VK_QUEUE_COMPUTE_BIT) != 0;
                    DeviceTree[i].QueueFamiliesInfo[j].Transfer = (flag & VK_QUEUE_TRANSFER_BIT) != 0;
                    VkBool32 VKbool = VK_FALSE;
                    vkGetPhysicalDeviceSurfaceSupportKHR(DeviceTree[i].PhysicalDevice,j,surface,&VKbool);
                    DeviceTree[i].QueueFamiliesInfo[j].Present = VKbool == VK_TRUE;
                };
                vkGetPhysicalDeviceSurfaceCapabilitiesKHR(DeviceTree[i].PhysicalDevice,surface,&DeviceTree[i].Details.capabilities);
                
                uint32_t minImageCount DeviceTree[i].Details.minImageCount;
                uint32_t maxImageCount DeviceTree[i].Details.maxImageCount;
                VkExtent2D crrentExtent DeviceTree[i].Details.currentExtent;
                VkExtent2D minImageExtent DeviceTree[i].Details.minImageExtent;
                VkExtent2D maxImageExtent DeviceTree[i].Details.maxImageExtent;
                uint32_t maxImageArrayLayers DeviceTree[i].Details.maxImageArrayLayers;
                VkSurfaceTransformFlagsKHR supportedTransforms DeviceTree[i].Details.supportedTransforms;
                VkSurfaceTransformFlagsBitsKHR currentTransform DeviceTree[i].Details.currentTransform;
                VkCompositeAlphaFlagsKHR supportedCompositeAlpha DeviceTree[i].Details.supportedCompositeAlpha;
                VkImageUsageFlags supportedUsageFlags DeviceTree[i].Details.supportedUsageFlags;


                std::string devinfo = std::format(
                    "IndexNumber: {} - DeviceID: {} \n"
                    "|-DeviceName: {} \n"
                    "|-DriverVersion: {} \n"
                    "|-SupportedAPIversione: {}",
                    i,
                    DeviceTree[i].DeviceProp.properties.deviceID,
                    DeviceTree[i].DeviceProp.properties.deviceName,
                    DeviceTree[i].DeviceProp.properties.driverVersion,
                    std::format("{}.{}.{}", VK_API_VERSION_MAJOR(version), VK_API_VERSION_MINOR(version), VK_API_VERSION_PATCH(version))
                );
                std::cout << devinfo << std::endl;
                std::cout << "|-QueuesInfo" << std::endl;
                for(uint32_t j = 0; j < QueueFamilyC;j++){
                    std::string que = std::format(
                        "  |-IndexNumber: {} \n"
                        "    |-NumberOfQueues: {} \n"
                        "    |-Graphics: {} \n"
                        "    |-Compute: {} \n"
                        "    |-Transfer: {} \n"
                        "    |-Present: {}",
                        j,
                        DeviceTree[i].QueueFamiliesInfo[j].QueueCount,
                        DeviceTree[i].QueueFamiliesInfo[j].Graphic,
                        DeviceTree[i].QueueFamiliesInfo[j].Compute,
                        DeviceTree[i].QueueFamiliesInfo[j].Transfer,
                        DeviceTree[i].QueueFamiliesInfo[j].Present
                    );

                    std::cout << que << std::endl;
                }
            }

            std::string index;
            std::cout << "Select GPU index" << std::endl;
            std::cin >> index;

            PrimaryDeviceIndex = std::stoi(index);
            std::cout << "Select GPU-Queue index" << std::endl;
            std::cin >> index;
            PrimaryQueueIndex = std::stoi(index);
        }


        void  createLogicalDevice(){

            uint32_t PropC;
            vkEnumerateDeviceExtensionProperties(DeviceTree[PrimaryDeviceIndex].PhysicalDevice,nullptr,&PropC,nullptr);
            DeviceTree[PrimaryDeviceIndex].ExtensionProps.resize(PropC);
            vkEnumerateDeviceExtensionProperties(DeviceTree[PrimaryDeviceIndex].PhysicalDevice,nullptr,&PropC,DeviceTree[PrimaryDeviceIndex].ExtensionProps.data());
            std::set<std::string> requiredExtensions(deviceExtensions.begin(), deviceExtensions.end());
            for (const auto& extension : DeviceTree[PrimaryDeviceIndex].ExtensionProps) {
                requiredExtensions.erase(extension.extensionName);
            }
            if(!requiredExtensions.empty()){
                for(auto& extension : requiredExtensions){
                    std::cout << std::format("Cant Enable Extension {}",extension) << std::endl;
                }
            }


            uint32_t QueueCount = DeviceTree[PrimaryDeviceIndex].QueueFamilies[PrimaryQueueIndex].queueFamilyProperties.queueCount;
            std::vector<float> queuePriority(QueueCount,1.0f);
            VkDeviceQueueCreateInfo QueueInfo{};
            QueueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            QueueInfo.queueFamilyIndex = PrimaryQueueIndex;
            QueueInfo.queueCount = QueueCount;
            QueueInfo.pQueuePriorities = queuePriority.data();

            VkPhysicalDeviceFeatures2 DeviceFeature{};
            DeviceFeature.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;


            VkDeviceCreateInfo CreateInfo{};
            CreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
            CreateInfo.pNext = &DeviceFeature;
            CreateInfo.pQueueCreateInfos = &QueueInfo;
            CreateInfo.pEnabledFeatures = nullptr;
            CreateInfo.queueCreateInfoCount = 1;
            CreateInfo.enabledExtensionCount   = static_cast<uint32_t>(deviceExtensions.size());
            CreateInfo.ppEnabledExtensionNames = deviceExtensions.data();

            if (vkCreateDevice(DeviceTree[PrimaryDeviceIndex].PhysicalDevice, &CreateInfo, nullptr, &DeviceTree[PrimaryDeviceIndex].LogicDevice) != VK_SUCCESS)
                throw std::runtime_error("failed to create logical device!");
            vkGetDeviceQueue(DeviceTree[PrimaryDeviceIndex].LogicDevice, PrimaryQueueIndex, 0, &DeviceTree[PrimaryDeviceIndex].Queue);

        };

        void CreateWindowSurface(){
            if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS)
                throw std::runtime_error("failed to create window surface!");
        }
};
int main(){
    vulkanapp app;
    app.window_height = 800;
    app.window_width = 800;
    app.window_title = "VULTEST";
    app.run();
}
