#include "tecma_engine_texture.hpp"

namespace TecmaEngine   {
    TecmaTexture::TecmaTexture()    {

    }

    const TecmaBuffer &TecmaTexture::GetTecmaBuffer() const { return TextureBuffer; }
    const VkImage &TecmaTexture::GetVkImage() const { return TextureImage; }
    const VkImageView &TecmaTexture::GetVkImageView() const { return TextureImageView; }
    const VkBufferImageCopy &TecmaTexture::GetVkBufferImageCopy() const { return ImageCopy; }
    const VkSampler &TecmaTexture::GetVkSampler() const { return TextureSampler; }

    void TecmaTexture::CleanTecmaTexture(
        const VkDevice &Device
    )   {
        TextureBuffer.CleanBufferClass(
            Device
        );

        vkDestroyImageView(
            Device,
            TextureImageView,
            nullptr
        );

        vkDestroyImage(
            Device,
            TextureImage,
            nullptr   
        );

        vkDestroySampler(
            Device,
            TextureSampler,
            nullptr
        );

        vkFreeMemory(
            Device,
            TextureImageViewMemory,
            nullptr
        );

    }   

    void TecmaTexture::LoadTexture(
        const std::string &TexturePath
    )   {


    }

    void TecmaTexture::CopyBufferToImage(
        const VkCommandBuffer &Commandbuffer,
        const VkImageLayout &ImageLayout
    )   {
        vkCmdCopyBufferToImage(
            Commandbuffer,
            TextureBuffer.GetBuffer(),
            TextureImage,
            ImageLayout,
            1,
            &ImageCopy
        );

    }

    void TecmaTexture::TextureBarrier(
        const VkCommandBuffer &Commandbuffer,
        const VkDevice &Device,
        const VkImageLayout &OldLayout,
        const VkImageLayout &NewLayout

    )   {
        VkImageMemoryBarrier Transfer{};
        Transfer.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        Transfer.oldLayout = OldLayout;
        Transfer.newLayout = NewLayout;
        Transfer.srcAccessMask = 0;
        Transfer.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        Transfer.image = TextureImage;
        Transfer.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        Transfer.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        Transfer.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        Transfer.subresourceRange.baseMipLevel = 0;
        Transfer.subresourceRange.levelCount = 1;
        Transfer.subresourceRange.baseArrayLayer = 0;
        Transfer.subresourceRange.layerCount = 1;

        vkCmdPipelineBarrier(
            Commandbuffer,
            VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,          
            VK_PIPELINE_STAGE_TRANSFER_BIT,  
            0,
            0, 
            nullptr,
            0, 
            nullptr,
            1, 
            &Transfer
        );

    }

    void TecmaTexture::CreateTexture(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkPhysicalDeviceMemoryProperties &MemoryProperties,
        const std::vector<uint32_t> &Indices
    )   {
        VkSamplerCreateInfo SamplerInfo{};
        VkImageCreateInfo ImageInfo{};
        VkImageViewCreateInfo ImageViewInfo{};
        VkMemoryAllocateInfo AllocationInfo{};

        TextureWidth = 2048;
        TextureHeight = 2048;

        ImageCopy.imageExtent.width = TextureWidth;
        ImageCopy.imageExtent.height = TextureHeight;
        ImageCopy.imageExtent.depth = 1;
        ImageCopy.imageOffset = {0, 0, 0};
        ImageCopy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        ImageCopy.imageSubresource.mipLevel = 0;
        ImageCopy.imageSubresource.baseArrayLayer = 0;
        ImageCopy.imageSubresource.layerCount = 1;
        ImageCopy.bufferImageHeight = 0;
        ImageCopy.bufferRowLength = 0;
        ImageCopy.bufferOffset = 0;

        uint32_t mipLevels = static_cast<uint32_t>(std::floor(std::log2(std::max(TextureWidth, TextureHeight)))) + 1;

        SamplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        SamplerInfo.pNext = nullptr;
        SamplerInfo.flags = 0;
        SamplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        SamplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        SamplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        SamplerInfo.compareEnable = VK_FALSE;
        SamplerInfo.anisotropyEnable = VK_TRUE;
        SamplerInfo.maxAnisotropy = 1.0f;
        SamplerInfo.unnormalizedCoordinates = VK_FALSE;
        SamplerInfo.magFilter = VK_FILTER_LINEAR;
        SamplerInfo.minFilter = VK_FILTER_LINEAR;
        SamplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        SamplerInfo.mipLodBias = 0.0f;
        SamplerInfo.minLod = 0.0f;
        SamplerInfo.maxLod = static_cast<float>(mipLevels);

        if(
            vkCreateSampler(
                Device,
                &SamplerInfo,
                nullptr,
                &TextureSampler
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkSampler for TecmaTexture!");

        ImageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        ImageInfo.pNext = nullptr;
        ImageInfo.flags = 0;
        ImageInfo.extent.width = static_cast<uint32_t>(TextureWidth);
        ImageInfo.extent.height = static_cast<uint32_t>(TextureHeight);
        ImageInfo.extent.depth = 1.0f;
        ImageInfo.format = TMA_ENGINE_USING_VK_FORMAT;
        ImageInfo.imageType = VK_IMAGE_TYPE_2D;
        ImageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        ImageInfo.mipLevels = mipLevels;
        ImageInfo.sharingMode = VK_SHARING_MODE_CONCURRENT;
        ImageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        ImageInfo.queueFamilyIndexCount = static_cast<uint32_t>(Indices.size());
        ImageInfo.pQueueFamilyIndices = Indices.data();
        ImageInfo.arrayLayers = 1;
        ImageInfo.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        ImageInfo.samples = GraphicsSettings.TecmaSample;

        if(
            vkCreateImage(
                Device,
                &ImageInfo,
                nullptr,
                &TextureImage
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkImage for TecmaTexture!");

        ImageViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        ImageViewInfo.pNext = nullptr;
        ImageViewInfo.flags = 0;
        ImageViewInfo.format = TMA_ENGINE_USING_VK_FORMAT;
        ImageViewInfo.image = TextureImage;
        ImageViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        ImageViewInfo.subresourceRange.baseArrayLayer = 0;
        ImageViewInfo.subresourceRange.baseMipLevel = 0;
        ImageViewInfo.subresourceRange.levelCount = 1;
        ImageViewInfo.subresourceRange.layerCount = 1; 
        ImageViewInfo.components.r = VK_COMPONENT_SWIZZLE_R;
        ImageViewInfo.components.g = VK_COMPONENT_SWIZZLE_G;
        ImageViewInfo.components.b = VK_COMPONENT_SWIZZLE_B;
        ImageViewInfo.components.a = VK_COMPONENT_SWIZZLE_A;
        ImageViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;

        VkMemoryRequirements MemoryRequirements;
        vkGetImageMemoryRequirements(Device, TextureImage, &MemoryRequirements);
        
        AllocationInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        AllocationInfo.pNext = nullptr;
        AllocationInfo.memoryTypeIndex = FindMemoryTypeIndex(
            PhysicalDevice,
            MemoryRequirements.memoryTypeBits, 
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            MemoryProperties
        );
        AllocationInfo.allocationSize = MemoryRequirements.size;

        if(
            vkAllocateMemory(
                Device,
                &AllocationInfo,
                nullptr,
                &TextureImageViewMemory
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to allocate VkDeviceMemory for TecmaTexture!");

        if(
            vkBindImageMemory(
                Device,
                TextureImage,
                TextureImageViewMemory,
                0
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to bind VkDeviceMemory for TecmaTexture!");
        
        if(
            vkCreateImageView(
                Device,
                &ImageViewInfo,
                nullptr,
                &TextureImageView
            )
            != 
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkImageView for TecmaTexture!");

        const std::string Path = "/home/michel0223/Pobrane/cottage_diffuse.rgba";

        LoadRGBAImage(
            Device,
            PhysicalDevice,
            MemoryProperties,
            Indices,
            Path,
            2048,
            2048
        );

    }

    void TecmaTexture::LoadPNGImage(
        const std::string &TexturePath
    )   {


    }

    void TecmaTexture::LoadJPGImage(
        const std::string &TexturePath
    )   {
        FILE* File;

        File = fopen(
            TexturePath.c_str(), "rb"
        );

        if(!File)
            throw std::runtime_error("Failed to load jpg file");

        fseek(File, 0, SEEK_END);
        long FileSize = ftell(File);
        rewind(File);

        if(FileSize <= 0) {
            fclose(File);
            throw std::runtime_error("Empty or invalid JPG file");
        }
    
        std::vector<uint8_t> JPGBuffer(FileSize);

        size_t ContentRead = fread(JPGBuffer.data(), 1, FileSize, File);
        fclose(File);

        if(ContentRead != static_cast<size_t>(FileSize))
            throw std::runtime_error("Failed to read complete JPG file");

        bool ReadingImage = false;
        size_t Index = 0;

        for(auto& Byte : JPGBuffer)    {
            uint8_t MarkerFucker = ((Byte << 8) | JPGBuffer[Index + 1]);
            
            if(
                ((MarkerFucker << 8) | JPGBuffer[Index + 1]) == TMA_ENGINE_JPG_START
            )   ReadingImage = true;    
            else if(
                ((MarkerFucker << 8) | JPGBuffer[Index + 1]) == TMA_ENGINE_JPG_END
            )   ReadingImage = false;

            if(ReadingImage)    {


            }

            Index++;

        }

    }

    void TecmaTexture::LoadRGBAImage(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const VkPhysicalDeviceMemoryProperties &MemoryProperties,
        const std::vector<uint32_t> &Indices,
        const std::string &TexturePath,
        const int ImageWidth,
        const int ImageHeight
    )   {
        FILE* File;

        File = fopen(
            TexturePath.c_str(), "rb"
        );

        if(!File)
            throw std::runtime_error("Failed to load jpg file");

        fseek(File, 0, SEEK_END);
        long FileSize = ftell(File);
        rewind(File);

        if(FileSize <= 0) {
            fclose(File);
            throw std::runtime_error("Empty or invalid JPG file");
        }
    
        ImageDataBuffer.resize(TextureWidth * TextureHeight * 4);

        size_t ContentRead = fread(ImageDataBuffer.data(), 1, FileSize, File);
        fclose(File);

        if(ContentRead != static_cast<size_t>(FileSize))
            throw std::runtime_error("Failed to read complete JPG file");

        TextureBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
            Indices,
            TextureWidth * TextureHeight * 4,
            ImageDataBuffer.data() 
        );

    }

}