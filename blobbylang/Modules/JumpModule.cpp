#include "JumpModule.hpp"
#include "ExpressionParser.hpp"
#include "../blobbylang.hpp"
using namespace LangBlobby;

void HandleJumpPoint(BlobbyLang* bl, const std::string& now)
{
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::JUMP_POINT, {bl->blob->jumpPoints.size()}));
    bl->blob->jumpPoints.push_back(BlobbyAssemblyJumpPoint(now));
}

void HandleGoto(BlobbyLang* bl)
{
    std::string name = bl->tokenizer.tokens.Advance();
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::GOTO, {name}));
}

void LangBlobby::JumpModule::Apply(BlobbyLang *bl, const std::string &now)
{
    if (bl->CheckDefinition(":", bl->tokenizer.tokens.Peek()))
    {
        HandleJumpPoint(bl, now);
        return;
    }
    if (bl->CheckDefinition("goto", now))
    {
        HandleGoto(bl);
    }
}