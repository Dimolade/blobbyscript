#pragma once
#include <cstdint>

namespace LangBlobby
{
    uint32_t mread32(uint32_t address);
    void mwrite32(uint32_t address, uint32_t value);

    void mwrite8(uint32_t address, uint8_t value);

    int Divide(int left, int right);
    int Modulo(int left, int right);
};