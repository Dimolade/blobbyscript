#include "blobbyblob.hpp"
using namespace LangBlobby;

BlobbySymbol *LangBlobby::BlobbyBlob::GetSymbol(std::string name)
{
    for (BlobbySymbol& bs : symbolTable)
    {
        if (bs.name == name) return &bs;
    }
    return nullptr;
}

BlobbyVariable *LangBlobby::BlobbyBlob::Get(std::string name)
{
    for (BlobbyVariable& bv : variables)
    {
        if (bv.name == name) return &bv;
    }
    return nullptr;
}

void LangBlobby::BlobbyBlob::Spawn(BlobbyAssembly* ba, BlobbyLang *bl)
{
    if (heapMemoryNeeded <= 0) return;
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {(uint32_t)0}));
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)0, heapMemoryNeeded}));
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)malloc}));
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)9, (uint32_t)0})); // r9 is this
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)0}));
}

void LangBlobby::BlobbyBlob::Despawn(BlobbyAssembly* ba, BlobbyLang *bl)
{
    if (heapMemoryNeeded <= 0) return;
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {(uint32_t)0}));
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)0, (uint32_t)9})); // r9 is this
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)free}));
    ba->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)0}));
}