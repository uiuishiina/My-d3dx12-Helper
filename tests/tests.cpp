#include <d3dx12.h>

#include <cassert>

int main()
{
    // ========================================
    // Transition barrier
    // ========================================
    {
        D3D12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
            nullptr,
            D3D12_RESOURCE_STATE_COPY_DEST,
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE
        );

        assert(
            barrier.Type ==
            D3D12_RESOURCE_BARRIER_TYPE_TRANSITION
        );

        assert(
            barrier.Flags ==
            D3D12_RESOURCE_BARRIER_FLAG_NONE
        );

        assert(barrier.Transition.pResource == nullptr);

        assert(
            barrier.Transition.StateBefore ==
            D3D12_RESOURCE_STATE_COPY_DEST
        );

        assert(
            barrier.Transition.StateAfter ==
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE
        );

        assert(
            barrier.Transition.Subresource ==
            D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES
        );
    }

    // ========================================
    // Aliasing barrier
    // ========================================
    {
        D3D12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Aliasing(
            nullptr,
            nullptr
        );

        assert(
            barrier.Type ==
            D3D12_RESOURCE_BARRIER_TYPE_ALIASING
        );

        assert(barrier.Aliasing.pResourceBefore == nullptr);
        assert(barrier.Aliasing.pResourceAfter == nullptr);
    }

    // ========================================
    // UAV barrier
    // ========================================
    {
        D3D12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::UAV(nullptr);

        assert(
            barrier.Type ==
            D3D12_RESOURCE_BARRIER_TYPE_UAV
        );

        assert(barrier.UAV.pResource == nullptr);
    }

    return 0;
}