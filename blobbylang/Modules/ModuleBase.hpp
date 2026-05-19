#pragma once
#include <string>

namespace LangBlobby
{
    class BlobbyLang;
    class Module
    {
        public:
        virtual void Apply(BlobbyLang* bl, const std::string& now) {}
    };
}