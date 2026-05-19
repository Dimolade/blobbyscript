#pragma once
#include "blobbytokenizer.hpp"
#include "blobbymodules.hpp"
#include "blobbyblob.hpp"
#include "blobbydefinition.hpp"
#include <string>

namespace LangBlobby
{
    class BlobbyLang
    {
        private:
        void GenerateAssembly();
        public:
        BlobbyAssembly* blob = nullptr; // Current assembly
        BlobbyBlob* currentBlob = nullptr;
        BlobbyVariable* currentVariable = nullptr;
        BlobbyAssembly compilation;
        std::vector<BlobbyBlob> blobs;
        std::vector<BlobbyDefinition> definitions;
        Tokenizer tokenizer;
        ModuleList moduleList;
        void Compile(std::string input);
        void Free();
        bool CheckDefinition(std::string ToCheck, std::string Compare);
        std::string GetDefinedFor(std::string ToCheck);
        Assembly& GetAssembly();
    };
}