#include "VariableModule.hpp"
#include "ExpressionParser.hpp"
#include "../BlobbySTD/BlobbySTD.hpp"
#include "../blobbylang.hpp"
using namespace LangBlobby;

void LangBlobby::VariableModule::Apply(BlobbyLang *bl, const std::string &now)
{
    if (bl->currentBlob == nullptr) return;
    BlobbySymbol* bs = bl->currentBlob->GetSymbol(now);
    if (bs == nullptr) return;
    std::string first = bl->tokenizer.tokens.Advance();
    if (bl->GetDefinedFor(first) != "") first = bl->GetDefinedFor(first);

    if (first[0] != '=') bl->tokenizer.tokens.Advance();

    ExpressionParser ep;
    ep.exit = 10;
    ep.Apply(bl, bl->tokenizer.tokens.Advance());

    switch (first[0])
    {
        case '=':
        switch (bs->stored)
        {
            case BlobbySymbol::BlobbySymbolStorage::REGISTER:
            {
                bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {bs->offset, (uint32_t)10}));
            }
            break;
            case BlobbySymbol::BlobbySymbolStorage::HEAP:
            {
                bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {(uint32_t)0}));
                bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)1, (uint32_t)10}));
                if (bs->offset == 0)
                {
                    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)0, (uint32_t)9}));
                }
                else
                {
                    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)2, bs->offset}));
                    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::ADDRR, {(uint32_t)0, (uint32_t)2, (uint32_t)9}));
                }
                bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)mwrite32}));
                bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)0}));
            }
            break;
        }
        break;
    }
}