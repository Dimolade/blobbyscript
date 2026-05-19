#include "DefinitionModule.hpp"
#include "../blobbylang.hpp"
using namespace LangBlobby;

void LangBlobby::DefintionModule::Apply(BlobbyLang *bl, const std::string &now)
{
    if (!bl->CheckDefinition("#", now)) return;
    std::string operation = bl->tokenizer.tokens.Advance();
    if (bl->CheckDefinition("define", operation))
    {
        std::string name = bl->tokenizer.tokens.Advance();
        std::string exchange = bl->tokenizer.tokens.Advance();
        bl->definitions.push_back(BlobbyDefinition(name, exchange));
    }
}