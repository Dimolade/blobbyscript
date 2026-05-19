#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class ReturnModule : public Module
    {
        void Apply(BlobbyLang* bl, const std::string& now);
    };
}