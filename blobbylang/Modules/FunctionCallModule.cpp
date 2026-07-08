#include "FunctionCallModule.hpp"
#include "ExpressionParser.hpp"
#include "../BlobbySTD/BlobbySTD.hpp"
#include "../blobbylang.hpp"
using namespace LangBlobby;

bool LangBlobby::FunctionCallModule::TryApply(BlobbyLang *bl, const std::string &now, BlobbyAssembly* target, BlobbyVariable* func, BlobbyBinding* bb)
{
    if (target == nullptr) return false;
    if (bl->currentBlob == nullptr) return false;
    if (bl->currentBlob->implementing == false || bl->currentBlob->implementingX == false) return false;
    if (func != nullptr || bb != nullptr) goto skipahead;
    for (BlobbyVariable& bv : bl->currentBlob->variables)
    {
        if (bv.name == now && bv.isfunction)
        {
            func = &bv;
            break;
        }
    }
    if (func == nullptr) return false;
    skipahead:
    std::string next = bl->tokenizer.tokens.Advance();
    if (!bl->CheckDefinition("(", next))
    {
        bl->tokenizer.tokens.iteration--;
        return false;
    }
    uint8_t currentR = 0;
    while (true)
    {
        std::string newNow = bl->tokenizer.tokens.Advance();
        if (bl->CheckDefinition(",", newNow)) continue;
        if (bl->CheckDefinition(")", newNow)) break;
        for (uint32_t i = 0; i < currentR; i++)
        {
            target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {i}));
        }

        ExpressionParser ep;
        ep.exit = currentR;
        ep.Apply(bl, newNow, target);

        for (int32_t i = currentR - 1; i >= 0; i--)
        {
            target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)i}));
        }
        currentR++;
    }
    if (bb == nullptr)
        target->Insert(&func->function);
    else
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {bb->address}));
    return true;
}

void LangBlobby::FunctionCallModule::Apply(BlobbyLang *bl, const std::string &now)
{
    BlobbyBinding* pb = bl->GetBinding(now);
    TryApply(bl, now, bl->blob, nullptr, pb);
}