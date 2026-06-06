#pragma once
#include "blobbytokenizer.hpp"
#include "blobbymodules.hpp"
#include "blobbyblob.hpp"
#include "blobbydefinition.hpp"
#include <string>

namespace LangBlobby
{
    class BlobbyBinding
    {
        public:
        std::string name;
        uint32_t address;

        BlobbyBinding(std::string n, uint32_t a) : name(n), address(a) {}
        BlobbyBinding() {}
    };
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
        std::string entryClass = "Program";
        std::string entryFunction = "main";
        std::vector<BlobbyBinding> bindings;
        void Bind(std::string n, uint32_t address);
        void Compile(std::string input);
        void Free();
        bool CheckDefinition(std::string ToCheck, std::string Compare);
        std::string GetDefinedFor(std::string ToCheck);
        Assembly& GetAssembly();

        BlobbyBinding* GetBinding(std::string name);

        BlobbyLang() {}
    };
}