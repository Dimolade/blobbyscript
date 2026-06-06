#include "DeleteModule.hpp"
#include "ExpressionParser.hpp"
#include "../BlobbySTD/BlobbySTD.hpp"
#include "../blobbylang.hpp"
using namespace LangBlobby;

void LangBlobby::DeleteModule::Apply(BlobbyLang *bl, const std::string &now)
{
    if (bl->currentBlob == nullptr) return;
    if (!bl->CheckDefinition("delete", now)) return;
    BlobbySymbol* bs = bl->currentBlob->GetSymbol(bl->tokenizer.tokens.Advance());
    if (bs == nullptr) return;
    if (bs->stored == BlobbySymbol::BlobbySymbolStorage::REGISTER) return;
    if (bs->offset != 0)
    {
        bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)1, bs->offset}));
        bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::ADDRR, {(uint32_t)0, (uint32_t)9, (uint32_t)1}));
    }
    else
        bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)0, (uint32_t)9}));

    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)mread32}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)free}));
}