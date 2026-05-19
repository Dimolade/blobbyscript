#pragma once
#include <vector>
#include "Modules/ModuleBase.hpp"
#include "Modules/ReturnModule.hpp"
#include "Modules/BlobModule.hpp"
#include "Modules/IfModule.hpp"
#include "Modules/JumpModule.hpp"
#include "Modules/VariableModule.hpp"
#include "Modules/DefinitionModule.hpp"
#include <memory>

namespace LangBlobby
{
    class ModuleList
    {
        public:
        std::vector<std::unique_ptr<Module>> modules;

        void Fire(BlobbyLang* bl, const std::string& now);

        ModuleList()
        {
            modules.push_back(std::unique_ptr<Module>(new ReturnModule()));
            modules.push_back(std::unique_ptr<Module>(new BlobModule()));
            modules.push_back(std::unique_ptr<Module>(new IfModule()));
            modules.push_back(std::unique_ptr<Module>(new JumpModule()));
            modules.push_back(std::unique_ptr<Module>(new VariableModule()));
            modules.push_back(std::unique_ptr<Module>(new DefintionModule()));
        }
    };
};