#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class IfModule : public Module
    {
        void Apply(BlobbyLang* bl, const std::string& now);
    };
}