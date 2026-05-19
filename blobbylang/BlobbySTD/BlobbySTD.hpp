#pragma once
#include <cstdint>

namespace LangBlobby
{
    uint32_t mread32(uint32_t address);
    void mwrite32(uint32_t address, uint32_t value);
};