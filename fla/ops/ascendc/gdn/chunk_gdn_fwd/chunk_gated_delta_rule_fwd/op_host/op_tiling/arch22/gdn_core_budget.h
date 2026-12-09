/**
 * Copyright (c) 2026 Tianjin University, Ltd.
 * CANN Open Software License Agreement Version 2.0.
 */

/*
 * \file gdn_core_budget.h
 * \brief 从 CANN tiling context 取出 Cube/Vector 预算并折算成有效 MIX_AIC_1_2 核组数。
 *
 * host tiling 的启动规模（blockDim）、任务映射与 workspace 分配必须使用同一有效预算，
 * 不能一处按物理核数、另一处按配额分配空间。零预算时返回 valid=false，由调用方
 * 报结构化参数错误，不能抬成 1 凭空制造资源。
 */

#ifndef GDN_CORE_BUDGET_H
#define GDN_CORE_BUDGET_H

#include <cstdint>

#include "tiling/platform/platform_ascendc.h"
#include "../../../op_kernel/internal/common/gdn_core_budget_policy.h"

namespace optiling {

struct GdnCoreBudget {
    uint32_t cubeNum{0};
    uint32_t vectorNum{0};
    uint32_t mixedCube{0};
    bool valid;
};


inline GdnCoreBudget GetGdnCoreBudget(const platform_ascendc::PlatformAscendC &platform,
                                      uint32_t vectorSubblocks = 0)
{
    if (vectorSubblocks == 0) {
        vectorSubblocks = platform.GetCurNpuArch() == NpuArch::DAV_9201
        ? 1U : GDN::GDN_MIX_VECTOR_SUBBLOCKS;
    }
    const uint32_t cube = platform.GetCoreNumAic();
    const uint32_t vector = platform.GetCoreNumAiv();
    const uint32_t mixed = std::min(cube, vector/vectorSubblocks);
    return {cube, vector, mixed, mixed != 0 };
}

}  // namespace optiling

#endif  // GDN_CORE_BUDGET_H
