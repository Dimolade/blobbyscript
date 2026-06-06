#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class DeleteModule : public Module
    {
        void Apply(BlobbyLang* bl, const std::string& now);
    };
}