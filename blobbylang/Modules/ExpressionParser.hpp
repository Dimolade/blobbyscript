#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include "../assemblinizer.hpp"
#include "../blobbytokenizer.hpp"

namespace LangBlobby
{
    class BlobbyLang;
    class BlobbySymbol;
    class ValueReturner
    {
        public:
        virtual void LoadValue(uint8_t reg, BlobbyLang* bl) {}
    };

    class IntValueReturner : public ValueReturner
    {
        public:
        uint32_t value;
        void LoadValue(uint8_t reg, BlobbyLang* bl) override;

        IntValueReturner(uint32_t v) : value(v) {}
    };

    class ReturnReturner : public ValueReturner
    {
        public:
        uint8_t thisReg = 0;
        void LoadValue(uint8_t reg, BlobbyLang* bl) override;
        ReturnReturner(uint8_t r = 0) : thisReg(r) {}
    };

    class SymbolReturner : public ValueReturner
    {
        public:
        BlobbySymbol* bs;
        void LoadValue(uint8_t reg, BlobbyLang* bl) override;
        SymbolReturner(BlobbySymbol* bb) : bs(bb) {}
    };

    class OperationExecutor
    {
        public:
        virtual void Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang* bl) {}
    };

    class AdditionExecutor : public OperationExecutor
    {
        public:
        void Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang* bl) override;
    };

    class SubtractionExecutor : public OperationExecutor
    {
        public:
        void Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang* bl) override;
    };

    class MultiplyExecutor : public OperationExecutor
    {
        public:
        void Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang* bl) override;
    };

    class CompareExecutor : public OperationExecutor
    {
        public:
        uint8_t mode = 0;
        void Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang* bl) override;
        CompareExecutor(uint8_t m) : mode(m) {}
    };

    class ExpressionParser
    {
        public:
        std::vector<ValueReturner*> values;
        std::vector<OperationExecutor*> operators;
        uint8_t exit = 0;
        uint8_t left = 1;
        uint8_t right = 2;
        uint8_t finalCMP = ASM_EQMODE::NONE;
        DataCont* strings;
        void Apply(BlobbyLang* bl, const std::string& now, DataCont* s = nullptr);
        void Parse(BlobbyLang* bl);

        bool IsEnds(char c);

        ~ExpressionParser()
        {
            for (auto* v : values) delete v;
            for (auto* o : operators) delete o;
        }
    };
}