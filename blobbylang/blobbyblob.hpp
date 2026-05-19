#pragma once
#include "blobbyassembly.hpp"

namespace LangBlobby
{
    class BlobbyLang;
    class BlobbyVariable
    {
        public:
        std::string name;
        BlobbyAssembly function;
        bool isfunction = false;
        uint index = 0;
        bool defined = false;
    };
    class BlobbyBlob
    {
        public:
        uint32_t heapMemoryNeeded = 0;
        BlobbyAssembly creation;
        BlobbyAssembly deletion;
        std::vector<BlobbySymbol> symbolTable;
        std::vector<BlobbyVariable> variables;
        std::string name;
        bool implementing = false;

        BlobbySymbol* GetSymbol(std::string name);

        BlobbyBlob()
        {
            symbolTable.push_back(BlobbySymbol("__return", 0, BlobbySymbol::BlobbySymbolStorage::REGISTER));
            symbolTable.push_back(BlobbySymbol("this", 9, BlobbySymbol::BlobbySymbolStorage::REGISTER));
        }

        BlobbyVariable* Get(std::string name);

        void Spawn(BlobbyAssembly* ba, BlobbyLang* bl);
        void Despawn(BlobbyAssembly* ba, BlobbyLang* bl);
    };
}