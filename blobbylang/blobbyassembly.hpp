#pragma once
#include <variant>
#include <string>
#include <cstdint>
#include "assemblinizer.hpp"

#ifndef uint
//typedef uint32_t uint;
#endif

namespace LangBlobby
{
    class BlobbyLang;
    enum class BlobbyAssemblyInstructionType
    {
        MOVRR,
        MOVRI,
        ADDRR,
        ADDRI,
        SUBRR,
        SUBRI,
        MULRR,
        CALL_FUNC,
        BXLR,
        CMP,
        ADDRREQ,
        PUSH,
        POP,
        MOVRIEQ,
        MRS_CPSR,
        MSR_CPSR_f,
        JUMP_POINT,
        GOTO
    };
    class BlobbyAssembly;
    class BlobbyAssemblyInstruction
    {
        public:
        #define BlobbyAssemblyArgType std::variant<uint32_t, std::string>
        BlobbyAssemblyInstructionType type;
        std::vector<BlobbyAssemblyArgType> args;
        void Apply(Assembly& am, BlobbyLang* bl, BlobbyAssembly* ba, uint8_t passI, uint currentInstructionCount);
        uint GetInstructionCount(BlobbyLang* bl);

        BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType t, std::vector<BlobbyAssemblyArgType> a) :
        type(t), args(a) {}
    };
    class BlobbyAssemblyJumpPoint
    {
        public:
        std::string name;
        bool defined = false;
        uint instructionIndex = 0;

        BlobbyAssemblyJumpPoint(std::string n) : name(n) {}
    };
    class BlobbyAssemblyGoto
    {
        public:
        std::string name;
        bool unresolved = true;
        uint instructionIndex = 0;
        BlobbyAssemblyGoto(std::string n, uint at) : name(n), instructionIndex(at) {}
    };
    class BlobbySymbol
    {
        public:
        enum BlobbySymbolStorage
        {
            HEAP,
            REGISTER
        };
        std::string name;
        uint32_t offset;
        uint8_t stored;

        BlobbySymbol(std::string n, uint32_t at, uint8_t storage) : name(n), offset(at), stored(storage) {}
    };
    class BlobbyAssembly
    {
        public:
        Assembly* assembly = nullptr;
        std::vector<BlobbyAssemblyInstruction> instructions;
        std::vector<BlobbyAssemblyJumpPoint> jumpPoints;
        std::vector<BlobbyAssemblyGoto> gotoPoints;
        BlobbyAssembly* depth = nullptr;
        BlobbyAssembly* parent = nullptr;
        uint8_t eqmode = ASM_EQMODE::NONE;
        uint8_t lasteq = ASM_EQMODE::NONE;

        ~BlobbyAssembly()
        {
            if (depth != nullptr)
                delete depth;
        }

        void GenerateAssembly(BlobbyLang* bl);
        void Insert(BlobbyAssembly* basm);
        uint GetInstructionCount(BlobbyLang* bl);
        BlobbyAssemblyJumpPoint* GetPoint(std::string name);
        BlobbyAssemblyGoto* GetGoto(std::string name, uint index);
    };
}