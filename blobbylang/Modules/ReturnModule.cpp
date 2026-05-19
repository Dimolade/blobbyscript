#include "ReturnModule.hpp"
#include "../blobbylang.hpp"
#include "ExpressionParser.hpp"
#include <iostream>

void LangBlobby::ReturnModule::Apply(BlobbyLang *bl, const std::string& now)
{
    if (!bl->CheckDefinition("returnset", now) && !bl->CheckDefinition("return", now)) return;
    std::string next = bl->tokenizer.tokens.Advance();
    bl->tokenizer.tokens.iteration--;
    if (next != ";")
    {
        ExpressionParser ep;
        ep.Apply(bl, bl->tokenizer.tokens.Advance());
    }
    if (bl->CheckDefinition("return", now))
    {
        bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::BXLR, {}));
    }
}