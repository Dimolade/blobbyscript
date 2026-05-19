#pragma once
#include <string>

namespace LangBlobby
{
    class BlobbyDefinition
    {
        public:
        std::string toReplace;
        std::string toReplaceWith;

        BlobbyDefinition(std::string a, std::string b) : toReplaceWith(a), toReplace(b) {}
    };
}