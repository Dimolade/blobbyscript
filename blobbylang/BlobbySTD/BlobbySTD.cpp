#include "BlobbySTD.hpp"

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
