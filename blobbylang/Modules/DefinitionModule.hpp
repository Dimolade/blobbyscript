#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class DefintionModule : public Module
    {
        void Apply(BlobbyLang* bl, const std::string& now);
    };
}