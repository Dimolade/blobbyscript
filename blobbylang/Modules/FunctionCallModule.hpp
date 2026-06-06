#pragma once
#include "ModuleBase.hpp"

namespace LangBlobby
{
    class BlobbyAssembly;
    class BlobbyVariable;
    class BlobbyBinding;
    class FunctionCallModule : public Module
    {
        public:
        void Apply(BlobbyLang* bl, const std::string& now);
        static bool TryApply(BlobbyLang* bl, const std::string& now, BlobbyAssembly* target, BlobbyVariable* func = nullptr, BlobbyBinding* bb = nullptr);
    };
}