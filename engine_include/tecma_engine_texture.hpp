#ifndef TECMA_ENGINE_TEXTURE_HPP
#define TECMA_ENGINE_TEXTURE_HPP

#include "tecma_engine_buffer.hpp"

namespace TecmaEngine   {
    class TecmaTexture  {
        public:
            TecmaTexture();

            const TecmaBuffer &GetTecmaBuffer() const;
            const VkImage &GetVkImage() const;
            const VkImageView &GetVkImageView() const;
            const VkBufferImageCopy &GetVkBufferImageCopy() const;
            const VkSampler &GetVkSampler() const;

            void CleanTecmaTexture(
                const VkDevice &Device
            );

            void LoadTexture(
                const std::string &TexturePath
            );

            void CreateTexture(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const TecmaGraphicsSettings &GraphicsSettings,
                const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties,
                const std::vector<uint32_t> &Indices
            );

            void CopyBufferToImage(
                const VkCommandBuffer &Commandbuffer,
                const VkImageLayout &ImageLayout
            );

            void TextureBarrier(
                const VkCommandBuffer &Commandbuffer,
                const VkDevice &Device,
                const VkImageLayout &OldLayout,
                const VkImageLayout &NewLayout
            );

        private:
            VkImage TextureImage;
            VkImageView TextureImageView;
            VkDeviceMemory TextureImageViewMemory;
            VkSampler TextureSampler;
            TecmaBuffer TextureBuffer;
            VkBufferImageCopy ImageCopy;
            int TextureWidth = 0;
            int TextureHeight = 0;

            std::vector<uint8_t> ImageDataBuffer;

            void LoadPNGImage(
                const std::string &TexturePath
            );

            void LoadJPGImage(
                const std::string &TexturePath
            );

            void LoadRGBAImage(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties,
                const std::vector<uint32_t> &Indices,
                const std::string &TexturePath,
                const int ImageWidth,
                const int ImageHeight
            );

    };

}

#endif