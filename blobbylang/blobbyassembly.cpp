#include "blobbyassembly.hpp"
#include "blobbylang.hpp"
using namespace LangBlobby;

void LangBlobby::BlobbyAssembly::GenerateAssembly(BlobbyLang* bl)
{
    Assembly as;
    for (uint i = 0; i < 3; i++)
    {
        if (i == 2) as.code.clear();
        uint ic = 0;
        //std::cout << "Pass " << std::to_string(i) << std::endl;
        for (BlobbyAssemblyInstruction& bai : instructions)
        {
            bai.Apply(as, bl, this, i, ic);
            //std::cout << "IC: " << std::to_string(ic);
            ic += bai.GetInstructionCount(bl);
            //std::cout << " -> " << std::to_string(ic) << std::endl;
        }
    }
    assembly->code.insert(assembly->code.end(), as.code.begin(), as.code.end());
}

void LangBlobby::BlobbyAssembly::Insert(BlobbyAssembly *basm)
{
    instructions.insert(std::end(instructions), std::begin(basm->instructions), std::end(basm->instructions));
}

uint LangBlobby::BlobbyAssembly::GetInstructionCount(BlobbyLang* bl)
{
    uint c = 0;
    for (BlobbyAssemblyInstruction& bai : instructions)
    {
        c += bai.GetInstructionCount(bl);
    }
    return c;
}

BlobbyAssemblyJumpPoint* LangBlobby::BlobbyAssembly::GetPoint(std::string name)
{
    for (BlobbyAssemblyJumpPoint& bajp : jumpPoints)
    {
        if (bajp.name == name) return &bajp;
    }
    return nullptr;
}

BlobbyAssemblyGoto *LangBlobby::BlobbyAssembly::GetGoto(std::string name, uint index)
{
    for (BlobbyAssemblyGoto& gt : gotoPoints)
    {
        if (gt.name == name && gt.instructionIndex == index) return &gt;
    }
    return nullptr;
}

void LangBlobby::BlobbyAssemblyInstruction::Apply(Assembly &am, BlobbyLang* bl, BlobbyAssembly* ba, uint8_t passI, uint currentInstructionCount)
{
    if (passI == 0 || passI == 2)
    switch (type)
    {
        case BlobbyAssemblyInstructionType::MOVRI:
        am.MOVRImm(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]), false);
        break;
        case BlobbyAssemblyInstructionType::MOVRR:
        am.MOVRR(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]));
        break;
        case BlobbyAssemblyInstructionType::BXLR:
        am.BXLR();
        break;
        case BlobbyAssemblyInstructionType::ADDRR:
        am.ADDRR(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]), std::get<uint32_t>(args[2]));
        break;
        case BlobbyAssemblyInstructionType::MULRR:
        am.MULRR(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]), std::get<uint32_t>(args[2]));
        break;
        case BlobbyAssemblyInstructionType::SUBRR:
        am.SUBRR(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]), std::get<uint32_t>(args[2]));
        break;
        case BlobbyAssemblyInstructionType::ADDRREQ:
        am.ADDRR(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]), std::get<uint32_t>(args[2]), std::get<uint32_t>(args[3]));
        break;
        case BlobbyAssemblyInstructionType::MOVRIEQ:
        am.MOVRImmEQ(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]), std::get<uint32_t>(args[2]));
        break;
        case BlobbyAssemblyInstructionType::CMP:
        am.CMPRR(std::get<uint32_t>(args[0]), std::get<uint32_t>(args[1]));
        break;
        case BlobbyAssemblyInstructionType::PUSH:
        am.PUSH(1 << std::get<uint32_t>(args[0]));
        break;
        case BlobbyAssemblyInstructionType::POP:
        am.POP(1 << std::get<uint32_t>(args[0]));
        break;
        case BlobbyAssemblyInstructionType::MRS_CPSR:
        am.MRS_CPSR(std::get<uint32_t>(args[0]));
        break;
        case BlobbyAssemblyInstructionType::MSR_CPSR_f:
        am.MSR_CPSR_f(std::get<uint32_t>(args[0]));
        break;
        case BlobbyAssemblyInstructionType::JUMP_POINT:
        if (passI == 0)
        {
            BlobbyAssemblyJumpPoint& bajp = ba->jumpPoints[std::get<uint32_t>(args[0])];
            bajp.defined = true;
            bajp.instructionIndex = currentInstructionCount;
        }
        break;
        case BlobbyAssemblyInstructionType::GOTO:
        if (passI == 0)
        {
            ba->gotoPoints.push_back(BlobbyAssemblyGoto(std::get<std::string>(args[0]), currentInstructionCount+3));
            for (int i = 0; i < 3; i++) am.NOP(); // dummies
        }
        else
        {
            BlobbyAssemblyJumpPoint* bajp = ba->GetPoint(std::get<std::string>(args[0]));
            if (bajp == nullptr) break;
            if (bajp->defined == false) break;
            BlobbyAssemblyGoto* bagoto = ba->GetGoto(std::get<std::string>(args[0]), currentInstructionCount+3);
            if (bagoto == nullptr) break;
            if (bagoto->unresolved) break;
            am.MOVRImm(1, ((bajp->instructionIndex - bagoto->instructionIndex)*4)-4, true);
            am.ADDRR(15,1,15);
        }
        break;
        case BlobbyAssemblyInstructionType::CALL_FUNC:
        am.CallFunction(std::get<uint32_t>(args[0]));
        break;
    }

    if (passI == 1)
    switch (type)
    {
        case BlobbyAssemblyInstructionType::GOTO:
        BlobbyAssemblyJumpPoint* bajp = ba->GetPoint(std::get<std::string>(args[0]));
        if (bajp == nullptr) break;
        if (bajp->defined == false) break;
        BlobbyAssemblyGoto* bagoto = ba->GetGoto(std::get<std::string>(args[0]), currentInstructionCount+3);
        if (bagoto == nullptr) break;
        bagoto->unresolved = false;
        bagoto->instructionIndex = currentInstructionCount+3;
        break;
    }
}

uint LangBlobby::BlobbyAssemblyInstruction::GetInstructionCount(BlobbyLang* bl)
{
    switch (type)
    {
        case BlobbyAssemblyInstructionType::MOVRI: return uint(Assembly::GetMOVRImmCount(std::get<uint32_t>(args[1])));
        case BlobbyAssemblyInstructionType::MOVRR: return uint(1);
        case BlobbyAssemblyInstructionType::BXLR: return uint(1);
        case BlobbyAssemblyInstructionType::ADDRR: return uint(1);
        case BlobbyAssemblyInstructionType::ADDRI: return uint(1);
        case BlobbyAssemblyInstructionType::ADDRREQ: return uint(1);
        case BlobbyAssemblyInstructionType::MOVRIEQ: return uint(1);
        case BlobbyAssemblyInstructionType::MULRR: return uint(1);
        case BlobbyAssemblyInstructionType::SUBRR: return uint(1);
        case BlobbyAssemblyInstructionType::SUBRI: return uint(1);
        case BlobbyAssemblyInstructionType::CMP: return uint(1);
        case BlobbyAssemblyInstructionType::PUSH: return uint(1);
        case BlobbyAssemblyInstructionType::POP: return uint(1);
        case BlobbyAssemblyInstructionType::MRS_CPSR: return uint(1);
        case BlobbyAssemblyInstructionType::MSR_CPSR_f: return uint(1);
        case BlobbyAssemblyInstructionType::JUMP_POINT: return uint(0);
        case BlobbyAssemblyInstructionType::GOTO: return uint(3);
        case BlobbyAssemblyInstructionType::CALL_FUNC: return uint(3+Assembly::GetMOVRImmCount(std::get<uint32_t>(args[0])));
    }
    return uint(0);
}
