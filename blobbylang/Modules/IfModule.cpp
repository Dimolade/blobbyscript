#include "IfModule.hpp"
#include "ExpressionParser.hpp"
#include "../blobbylang.hpp"
using namespace LangBlobby;

void ClosingBrackets(BlobbyLang* bl)
{
    if (bl->blob == nullptr) return;
    if (bl->blob->parent == nullptr)
    {
        bl->currentBlob->implementingX = false;
        return;
    }
    BlobbyAssembly* topasm = bl->blob->parent;
    uint count = topasm->depth->GetInstructionCount(bl);
    int steps = (count*4)-4;
    topasm->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)1, (uint32_t)steps}));
    topasm->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::ADDRREQ, {(uint32_t)15, (uint32_t)1, (uint32_t)15, (uint32_t)ASM_EQMODE::Invert(topasm->depth->eqmode)}));
    topasm->Insert(topasm->depth);
    topasm->lasteq = topasm->depth->eqmode;
    delete topasm->depth;
    topasm->depth = nullptr;
    bl->blob = topasm;
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MSR_CPSR_f, {(uint32_t)11}));
}

void IfOrElse(BlobbyLang* bl, const std::string &now)
{
    uint8_t eqm = ASM_EQMODE::NONE;
    if (bl->CheckDefinition("if", now))
    {
        bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {(uint32_t)0}));
        ExpressionParser ep;
        ep.Apply(bl, bl->tokenizer.tokens.Advance());
        bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)0})); // CMP: result
        eqm = ep.finalCMP;
    }
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MRS_CPSR, {(uint32_t)11}));
    BlobbyAssembly* newDepth = new BlobbyAssembly();
    bl->blob->depth = newDepth;
    newDepth->parent = bl->blob;
    newDepth->eqmode = bl->CheckDefinition("if", now) ? eqm : ASM_EQMODE::Invert(bl->blob->lasteq);
    bl->blob = newDepth;
}

void LangBlobby::IfModule::Apply(BlobbyLang *bl, const std::string &now)
{
    if (bl->CheckDefinition("}", now))
    {
        ClosingBrackets(bl);
        return;
    }
    else if (bl->CheckDefinition("if", now) || bl->CheckDefinition("else", now))
    {
        IfOrElse(bl,now);
    }
}