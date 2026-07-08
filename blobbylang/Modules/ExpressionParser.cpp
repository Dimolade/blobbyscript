#include "ExpressionParser.hpp"
#include "../blobbylang.hpp"
#include "../BlobbySTD/BlobbySTD.hpp"
#include "FunctionCallModule.hpp"
#include <iostream>
#include <cstdint>
using namespace LangBlobby;

void LangBlobby::ExpressionParser::Apply(BlobbyLang* bl, const std::string& now, BlobbyAssembly* target, DataCont* s)
{
    DataCont* cont = s;
    if (target == nullptr) target = bl->blob;
    if (s == nullptr)
        cont = &bl->tokenizer.tokens;
    std::string current = now;
    if (bl->GetDefinedFor(current) != "") current = bl->GetDefinedFor(current);
    std::string next = cont->Current();
    if (bl->GetDefinedFor(next) != "") next = bl->GetDefinedFor(next);
    bool exitEarly = true;
    while (!IsEnds(current[0]))
    {
        exitEarly = false;
        BlobbyVariable* pv = bl->currentBlob->Get(current);
        BlobbyBinding* bb = bl->GetBinding(current);
        if (current == "-" && isdigit(next[0]))
        {
            values.push_back(new IntValueReturner(stoi(next)*-1));
            cont->iteration++;
        }
        else if (isdigit(current[0]))
        {
            values.push_back(new IntValueReturner(stoi(current)));
        }
        else if (current == "=" && next == "=")
        {
            operators.push_back(new CompareExecutor(ASM_EQMODE::EQUAL));
            cont->iteration++;
            finalCMP = ASM_EQMODE::EQUAL;
        }
        else if (current == "!" && next == "=")
        {
            operators.push_back(new CompareExecutor(ASM_EQMODE::NOTEQUAL));
            cont->iteration++;
            finalCMP = ASM_EQMODE::NOTEQUAL;
        }
        else if (current == ">" && next == "=")
        {
            operators.push_back(new CompareExecutor(ASM_EQMODE::GREATEREQUAL));
            cont->iteration++;
            finalCMP = ASM_EQMODE::GREATEREQUAL;
        }
        else if (current == "<" && next == "=")
        {
            operators.push_back(new CompareExecutor(ASM_EQMODE::LESSEQUAL));
            cont->iteration++;
            finalCMP = ASM_EQMODE::LESSEQUAL;
        }
        else if (current == "<")
        {
            operators.push_back(new CompareExecutor(ASM_EQMODE::LESS));
            finalCMP = ASM_EQMODE::LESS;
        }
        else if (current == ">")
        {
            operators.push_back(new CompareExecutor(ASM_EQMODE::GREATER));
            finalCMP = ASM_EQMODE::GREATER;
        }
        else if (pv != nullptr && pv->isfunction == true && next == "(")
        {
            BlobbyAssembly* ba = new BlobbyAssembly();
            if (FunctionCallModule::TryApply(bl, current, ba, pv))
                values.push_back(new FunctionCallExecutor(pv, ba));
            else
            {
                values.push_back(new IntValueReturner(0));
            }
        }
        else if (bb != nullptr && next == "(")
        {
            BlobbyAssembly* ba = new BlobbyAssembly();
            if (FunctionCallModule::TryApply(bl, current, ba, pv, bb))
                values.push_back(new FunctionCallExecutor(pv, ba, bb));
            else
            {
                values.push_back(new IntValueReturner(0));
            }
        }
        else
        {
            BlobbySymbol* bs = bl->currentBlob->GetSymbol(current);
            if (bs != nullptr)
            {
                values.push_back(new SymbolReturner(bs));
            }
            else
            switch (current[0])
            {
                case '+': operators.push_back(new AdditionExecutor()); break;
                case '-': operators.push_back(new SubtractionExecutor()); break;
                case '*': operators.push_back(new MultiplyExecutor()); break;
                case '/': operators.push_back(new DivisionExecutor()); break;
                case '%': operators.push_back(new ModuloExecutor()); break;
                default:
                {
                    values.push_back(new StringReturner(current));
                }
                break;
            }
        }
        current = cont->Advance();
        if (bl->GetDefinedFor(current) != "") current = bl->GetDefinedFor(current);
        next = cont->Peek();
        if (bl->GetDefinedFor(next) != "") next = bl->GetDefinedFor(next);
    }
    if (!exitEarly)
        cont->iteration--;
    
    Parse(bl, target);
}

void LangBlobby::ExpressionParser::Parse(BlobbyLang *bl, BlobbyAssembly* target)
{
    if (operators.size() == 0 && values.size() >= 1)
    {
        values[0]->LoadValue(exit, bl, target);
    }
    for (int i = 0; i < operators.size(); i++)
    {
        values[i]->LoadValue(left, bl, target);
        values[i+1]->LoadValue(right, bl, target);
        operators[i]->Apply(left, right, exit, bl);
    }
}

bool LangBlobby::ExpressionParser::IsEnds(char c)
{
    switch (c)
    {
        case ',': return true;
        case ';': return true;
        case ')': return true;
        case '{': return true;
    };
    return false;
}

void LangBlobby::AdditionExecutor::Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang *bl)
{
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::ADDRR, {exit, left, right}));
}

void LangBlobby::IntValueReturner::LoadValue(uint8_t reg, BlobbyLang *bl, BlobbyAssembly* target)
{
    target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {reg, value}));
}

void LangBlobby::ReturnReturner::LoadValue(uint8_t reg, BlobbyLang *bl, BlobbyAssembly* target)
{
    target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {reg, thisReg}));
}

void LangBlobby::CompareExecutor::Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang *bl)
{
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CMP, {left, right}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {exit, (uint32_t)0})); // 0 = false
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRIEQ, {exit, (uint32_t)1, mode})); // 1 = true
}

void LangBlobby::SymbolReturner::LoadValue(uint8_t reg, BlobbyLang *bl, BlobbyAssembly* target)
{
    switch (bs->stored)
    {
        case BlobbySymbol::BlobbySymbolStorage::REGISTER:
        if (reg == 0 && bs->offset == 0) break;
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {reg, bs->offset}));
        break;
        case BlobbySymbol::BlobbySymbolStorage::HEAP:
        if (reg != 0)
            target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {(uint32_t)0}));
        if (bs->offset == 0)
        {
            target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)0, (uint32_t)9}));
        }
        else
        {
            target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)2, bs->offset}));
            target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::ADDRR, {(uint32_t)0, (uint32_t)2, (uint32_t)9}));
        }
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)mread32}));
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)reg, (uint32_t)0}));
        if (reg != 0)
            target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)0}));
        break;
    }
}

void LangBlobby::MultiplyExecutor::Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang *bl)
{
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MULRR, {exit, left, right}));
}

void LangBlobby::SubtractionExecutor::Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang *bl)
{
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::SUBRR, {exit, left, right}));
}

void LangBlobby::FunctionCallExecutor::LoadValue(uint8_t reg, BlobbyLang *bl, BlobbyAssembly* target)
{
    if (reg != 0)
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {(uint32_t)0}));

    target->Insert(ba);

    if (reg != 0)
    {
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)reg, (uint32_t)0}));
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)0}));
    }
    delete ba;
}

void LangBlobby::StringReturner::LoadValue(uint8_t reg, BlobbyLang *bl, BlobbyAssembly *target)
{
    uint32_t stringSize = toreturn.size()+1; // null terminator, Arnold Schwarznegger RAughhh
    target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)0, stringSize}));
    target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)malloc}));
    target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::PUSH, {(uint32_t)0}));
    for (int i = 0; i < stringSize; i++)
    {
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)1, (uint32_t)((i+1 < stringSize) ? toreturn[i] : '\0')}));
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)mwrite8}));
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRI, {(uint32_t)2, (uint32_t)1}));
        target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::ADDRR, {(uint32_t)0,(uint32_t)0,(uint32_t)2}));
    }
    target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::POP, {(uint32_t)0}));
    target->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)reg, (uint32_t)0}));
}

void LangBlobby::DivisionExecutor::Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang *bl)
{
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)0, (uint32_t)left}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)1, (uint32_t)right}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)Divide}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)exit, (uint32_t)0}));
}

void LangBlobby::ModuloExecutor::Apply(uint8_t left, uint8_t right, uint8_t exit, BlobbyLang *bl)
{
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)0, (uint32_t)left}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)1, (uint32_t)right}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::CALL_FUNC, {(uint32_t)Modulo}));
    bl->blob->instructions.push_back(BlobbyAssemblyInstruction(BlobbyAssemblyInstructionType::MOVRR, {(uint32_t)exit, (uint32_t)0}));
}
