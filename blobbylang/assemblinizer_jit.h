#pragma once
#define kynex_CTRL

#include "assemblinizer.hpp"

typedef uint32_t(*Fn_t)(uint32_t);

struct Assembly_Runner_Result
{
    bool success;
    std::string failReason;

    Assembly_Runner_Result(bool s, std::string fr = "") :
    success(s), failReason(fr) {}
};

struct Assembly_Runner
{
    inline static Assembly_Runner_Result Load(Assembly& ASM, uint32_t index = 0)
    {
        if (ASM.startAddress == 0)
        {
            if (!ASM.allocStartAddress())
            {
                return Assembly_Runner_Result(false, "Failed allocating code block.");
            }
            if (!ASM.setupInstructions())
            {
                return Assembly_Runner_Result(false, "Failed copying instructions.");
            }
            Assembly_Map_Result mr = ASM.commitCodeRegion();
            if (!mr.success)
            {
                std::stringstream ss;
                ss << "Failed mapping code region: 0x"
                << std::setfill('0') << std::setw(8) << std::hex << mr.result;
                return Assembly_Runner_Result(false, ss.str());
            }
            if (!ASM.allocStartAddress_AfterCommit(index))
            {
                return Assembly_Runner_Result(false, "Failed retrieving address of function.");
            }
        }
        return Assembly_Runner_Result(true);
    }
    inline static uint32_t Run(Assembly& ASM, uint32_t input = 0, uint32_t index = 0)
    {
        if (ASM.startAddress == 0)
        {
            return -1;
        }
        Fn_t t = (Fn_t)ASM.startAddress;
        uint32_t out = t(input);
        return out;
    }

    inline static void Unallocate(Assembly ASM)
    {
        if (ASM.startAddress == 0) return;
        ASM.unalloc();
    }
};
