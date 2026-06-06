#include "BlobModule.hpp"
#include "../blobbylang.hpp"
using namespace LangBlobby;

bool TryHandleBlob(BlobbyLang *bl, const std::string &now)
{
    if (bl->CheckDefinition("blob", now) == false) return true;
    BlobbyBlob& newBlob = bl->blobs.emplace_back();
    bl->currentBlob = &newBlob;
    bl->blob = nullptr;
    std::string name = bl->tokenizer.tokens.Advance();
    if (bl->GetDefinedFor(name) != "") name = bl->GetDefinedFor(name);
    newBlob.name = name;
    return false;
}

void HandleDeclaredVar(BlobbyLang* bl, BlobbyVariable* bv)
{
    if (bl->currentBlob->implementing == false) return;
    bl->blob = &bv->function;
    bl->currentBlob->implementingX = true;
}

bool TryHandleVar(BlobbyLang *bl, std::string now)
{
    if (bl->currentBlob != nullptr)
    {
        if (bl->currentBlob->implementing && bl->currentBlob->implementingX == false)
        for (BlobbyVariable& bv : bl->currentBlob->variables)
        {
            if (bv.isfunction && bl->CheckDefinition(bv.name, now))
            {
                bl->currentVariable = &bv;
                HandleDeclaredVar(bl, &bv);
                return false;
            }
        }
    }
    if (bl->CheckDefinition("var", now) == false) return true;
    std::string name = bl->tokenizer.tokens.Advance();
    if (bl->GetDefinedFor(name) != "") name = bl->GetDefinedFor(name);
    BlobbyVariable* exists = bl->currentBlob->Get(name);
    if (exists != nullptr)
    {
        bl->currentVariable = exists;
        HandleDeclaredVar(bl, exists);
        return false;
    }
    BlobbyVariable& newVar = bl->currentBlob->variables.emplace_back();
    bl->currentVariable = &newVar;
    newVar.name = name;
    std::string next = bl->tokenizer.tokens.Advance();
    if (bl->CheckDefinition("(", next) == false)
    {
        bl->currentBlob->heapMemoryNeeded += 4;
        uint32_t offset = 0;
        for (BlobbyVariable& bv : bl->currentBlob->variables)
        {
            if (bv.isfunction == false) offset += 4;
        }
        offset -= 4;
        bl->currentBlob->symbolTable.push_back(BlobbySymbol(name, offset, BlobbySymbol::BlobbySymbolStorage::HEAP));
        bl->tokenizer.tokens.iteration--;
        return false;
    }
    newVar.isfunction = true;
    return false;
}

bool TryHandleImpl(BlobbyLang *bl, const std::string &now)
{
    if (!bl->CheckDefinition("impl", now)) return true;
    bl->currentBlob->implementing = true;
    return false;
}

bool TryHandleDelCre(BlobbyLang *bl, const std::string &now)
{
    if (!bl->CheckDefinition("creation", now) && !bl->CheckDefinition("deletion", now)) return true;
    bl->currentBlob->implementingX = true;
    if (bl->CheckDefinition("creation", now))
        bl->blob = &bl->currentBlob->creation;
    else
        bl->blob = &bl->currentBlob->deletion;
    return false;
}

void LangBlobby::BlobModule::Apply(BlobbyLang *bl, const std::string &now)
{
    if (TryHandleBlob(bl, now))
    if (TryHandleVar(bl, now))
    if (TryHandleDelCre(bl, now))
        TryHandleImpl(bl, now);
}