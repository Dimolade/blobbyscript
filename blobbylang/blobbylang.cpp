#include "blobbylang.hpp"

void LangBlobby::BlobbyLang::GenerateAssembly()
{
    blob = &compilation;
    Assembly* a = new Assembly();
    blob->assembly = a;
    for (BlobbyBlob& b : blobs)
    {
        if (b.name == entryClass)
        {
            BlobbyAssembly bac;
            b.Spawn(&bac, this);
            bac.assembly = blob->assembly;
            bac.GenerateAssembly(this);
            b.creation.assembly = blob->assembly;
            b.creation.GenerateAssembly(this);
            for (BlobbyVariable& var : b.variables)
            {
                if (var.name == entryFunction && var.isfunction)
                {
                    var.function.assembly = blob->assembly;
                    var.function.GenerateAssembly(this);
                    b.deletion.assembly = blob->assembly;
                    b.Despawn(&b.deletion, this);
                    b.deletion.instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::BXLR, {}));
                    b.deletion.GenerateAssembly(this);
                    goto bums;
                }
            }
        }
    }
    bums:
}

void LangBlobby::BlobbyLang::Compile(std::string input)
{
    tokenizer.tokenize(input);
    while (tokenizer.tokens.iteration < tokenizer.tokens.data.size())
    {
        std::string t = tokenizer.tokens.Advance();
        if (!t.empty()) moduleList.Fire(this, t);
    }
    GenerateAssembly();
}

void LangBlobby::BlobbyLang::Free()
{
    if (compilation.assembly != nullptr)
        delete compilation.assembly;
}

bool LangBlobby::BlobbyLang::CheckDefinition(std::string ToCheck, std::string Compare)
{
    if (Compare == ToCheck) return true;
    for (BlobbyDefinition& bd : definitions)
    {
        if (bd.toReplace == ToCheck && bd.toReplaceWith == Compare)
        {
            return true;
        }
    }
    return false;
}

std::string LangBlobby::BlobbyLang::GetDefinedFor(std::string ToCheck)
{
    for (BlobbyDefinition& bd : definitions)
    {
        if (bd.toReplaceWith == ToCheck)
        {
            return bd.toReplace;
        }
    }
    return "";
}

Assembly &LangBlobby::BlobbyLang::GetAssembly()
{
    return *blob->assembly;
}

void LangBlobby::BlobbyLang::Bind(std::string n, uint32_t address)
{
    bindings.push_back(BlobbyBinding(n, address));
}

LangBlobby::BlobbyBinding *LangBlobby::BlobbyLang::GetBinding(std::string name)
{
    for (BlobbyBinding& bv : bindings)
    {
        if (bv.name == name) return &bv;
    }
    return nullptr;
}