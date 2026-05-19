#include "blobbymodules.hpp"

void LangBlobby::ModuleList::Fire(BlobbyLang *bl, const std::string &now)
{
    for (auto&& module : modules)
    {
        module->Apply(bl, now);
    }
}