#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class JumpModule : public Module
    {
        void Apply(BlobbyLang* bl, const std::string& now);
    };
}