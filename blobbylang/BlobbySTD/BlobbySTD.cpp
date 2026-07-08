#include "BlobbySTD.hpp"
#include "libdivide.h"

uint32_t LangBlobby::mread32(uint32_t address)
{
    volatile uint32_t* ptr = (uint32_t*)address;
    return *ptr;
}

void LangBlobby::mwrite32(uint32_t address, uint32_t value)
{
    volatile uint32_t* ptr = (uint32_t*)address;
    *ptr = value;
}

void LangBlobby::mwrite8(uint32_t address, uint8_t value)
{
    volatile uint8_t* ptr = (uint8_t*)address;
    *ptr = value;
}

int LangBlobby::Divide(int left, int right)
{
    libdivide::divider<int> fast_d(right);
    return left/fast_d;
}

int LangBlobby::Modulo(int left, int right)
{
    return left % right;
}
