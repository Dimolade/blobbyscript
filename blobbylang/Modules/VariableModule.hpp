#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class VariableModule : public Module
    {
        void Apply(BlobbyLang* bl, const std::string& now);
    };
}