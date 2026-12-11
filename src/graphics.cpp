#include "graphics.h"
#include "pch.h"

#include <RE/B/BSGraphics.h>

namespace f4ffmpeg
{
    namespace
    {
        REX::W32::ID3D11Device* d3d11Device = nullptr;
        REX::W32::ID3D11DeviceContext* d3d11DeviceContext = nullptr;

        bool graphicsInitialized = false;
    }

    bool initializeGraphics()
    {
        auto* rendererData = RE::BSGraphics::GetRendererData();

        if (rendererData == nullptr)
        {
            return false;
        }

        if (!rendererData->initialized)
        {
            return false;
        }

        if (rendererData->device == nullptr)
        {
            return false;
        }

        if (rendererData->context == nullptr)
        {
            return false;
        }

        const auto deviceFlags =
            rendererData->device->GetCreationFlags();

        if (deviceFlags & REX::W32::D3D11_CREATE_DEVICE_SINGLETHREADED)
        {
            REX::ERROR("Cannot create video textures on worker threads: Fallout's D3D11 device is single-threaded.");
            return false;
        }

        d3d11Device = rendererData->device;
        d3d11DeviceContext = rendererData->context;

        constexpr std::uint32_t videoSupportFlag =
            0x800;

        REX::DEBUG(
            "Fallout D3D11 creation flags: 0x{:X}",
            deviceFlags
        );

        REX::DEBUG(
            "Fallout D3D11 VIDEO_SUPPORT flag: {}",
            (deviceFlags & videoSupportFlag) != 0
        );
        graphicsInitialized = true;
        return true;
    }

    bool isGraphicsInitialized()
    {
        return graphicsInitialized;
    }

    REX::W32::ID3D11Device* getD3D11Device()
    {
        return d3d11Device;
    }

    REX::W32::ID3D11DeviceContext* getD3D11DeviceContext()
    {
        return d3d11DeviceContext;
    }
}
