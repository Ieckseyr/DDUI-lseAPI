#include "ModEntry.h"
#include "DDUIExporter.h"
#include "FormStore.h"
#include "FormInterceptor.h"
#include <ll/api/mod/RegisterHelper.h>

namespace ddui_export {

ModEntry& ModEntry::getInstance() {
    static ModEntry instance;
    return instance;
}

bool ModEntry::load() {
    auto& logger = getSelf().getLogger();
    logger.info("DDUI LSE Export loading...");
    FormInterceptor::installHook();
    DDUIExporter::exportAll();
    return true;
}

bool ModEntry::enable() {
    getSelf().getLogger().info("DDUI LSE Export enabled.");
    return true;
}

bool ModEntry::disable() {
    auto& logger = getSelf().getLogger();
    logger.info("DDUI LSE Export disabling...");
    FormInterceptor::uninstallHook();
    FormStore::getInstance().clear();
    logger.info("DDUI LSE Export disabled.");
    return true;
}

}

LL_REGISTER_MOD(ddui_export::ModEntry, ddui_export::ModEntry::getInstance());
