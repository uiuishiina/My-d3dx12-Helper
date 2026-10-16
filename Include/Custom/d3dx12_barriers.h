#pragma once

#include<d3d12.h>

struct CD3DX12_RESOURCE_BARRIER : public D3D12_RESOURCE_BARRIER
{
    /// <summary>
    /// コンストラクタ
    /// </summary>
    CD3DX12_RESOURCE_BARRIER() = default;

    /// <summary>
    /// 引数付きコンストラクタ
    /// </summary>
    /// <param name="barrier">リソースバリア設定</param>
    explicit CD3DX12_RESOURCE_BARRIER(
        const D3D12_RESOURCE_BARRIER& barrier
    ) noexcept :
        D3D12_RESOURCE_BARRIER(barrier) 
    {}

    /// <summary>
    /// 参照演算子
    /// </summary>
    operator const D3D12_RESOURCE_BARRIER& () const noexcept
    {
        return *this;
    }

    /// <summary>
    /// 遷移関数
    /// </summary>
    /// <param name="resource">遷移するリソース</param>
    /// <param name="stateBefore">遷移前リソースステート</param>
    /// <param name="stateAfter">遷移後リソースステート</param>
    /// <param name="subresource">サブリソース番号</param>
    /// <param name="flags">フラグ設定</param>
    /// <returns>遷移リソースバリア設定</returns>
    static CD3DX12_RESOURCE_BARRIER Transition(
        ID3D12Resource* resource,
        D3D12_RESOURCE_STATES stateBefore,
        D3D12_RESOURCE_STATES stateAfter,
        UINT subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,
        D3D12_RESOURCE_BARRIER_FLAGS flags = D3D12_RESOURCE_BARRIER_FLAG_NONE
    ) noexcept {

        D3D12_RESOURCE_BARRIER result{};

        result.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        result.Flags = flags;

        result.Transition.pResource = resource;
        result.Transition.StateBefore = stateBefore;
        result.Transition.StateAfter = stateAfter;
        result.Transition.Subresource = subresource;

        return CD3DX12_RESOURCE_BARRIER{ result };
    }

    /// <summary>
    /// エイリアシング関数
    /// </summary>
    /// <param name="pResourceBefore">エイリアス元リソース</param>
    /// <param name="pResourceAfter">エイリアス先リソース</param>
    /// <returns>エイリアシングリソースバリア設定</returns>
    static CD3DX12_RESOURCE_BARRIER Aliasing(
        ID3D12Resource* pResourceBefore,
        ID3D12Resource* pResourceAfter
    ) noexcept {

        D3D12_RESOURCE_BARRIER result{};
        
        result.Type = D3D12_RESOURCE_BARRIER_TYPE_ALIASING;
        result.Aliasing.pResourceBefore = pResourceBefore;
        result.Aliasing.pResourceAfter = pResourceAfter;

        return CD3DX12_RESOURCE_BARRIER{ result };
    }

    /// <summary>
    /// UAV関数
    /// </summary>
    /// <param name="pResource">UAVにするリソース</param>
    /// <returns>UAVリソースバリア設定</returns>
    static CD3DX12_RESOURCE_BARRIER UAV(
        ID3D12Resource* pResource
    ) noexcept {
        D3D12_RESOURCE_BARRIER result{};
        
        result.Type = D3D12_RESOURCE_BARRIER_TYPE_UAV;
        result.UAV.pResource = pResource;

        return CD3DX12_RESOURCE_BARRIER{ result };
    }
};