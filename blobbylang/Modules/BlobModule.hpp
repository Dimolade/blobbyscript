#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class BlobModule : public Module
    {
        void Apply(BlobbyLang* bl, const std::string& now);
    };
}